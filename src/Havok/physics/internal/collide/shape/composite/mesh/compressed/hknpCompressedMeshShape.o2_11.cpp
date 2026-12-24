// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141589220
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hkcdTreeQueries_binary_hknpCompressedMeshShape_4 {
#define HK_DISABLE_MATH_CONSTRUCTORS 1
#define HK_DISABLE_OLD_VECTOR4_INTERFACE 1
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION 1

// src: PDB 1.10.155
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

struct hknpCollisionQueryCollector : hkBaseObject
{
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;

	__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }
};

namespace hkAabbUtil
{
	// src: PC_PDB_2019 0x1417c3bd0
	void __cdecl calcAabb(const hkTransformf& transform, const hkAabb& aabb, hkAabb& result);
}

namespace hkcdStaticTree
{
// src: PDB 1.10.155
struct Codec3Axis
{
	hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

	unsigned char m_xyz[3];

	// src: PC_PDB_2019 0x141578160
	static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& childA, const Codec3Axis& childB, hkAabb& aabbOutA, hkAabb& aabbOutB)
	{
		hkVector4f extent;
		extent.setSub(parent.m_max, parent.m_min);
		extent.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

		hkIntVector raw[2], bits[2];
		raw[0].load<1>((const hkUint32*)&childA);
		bits[0].setSplit8To32(raw[0]);
		raw[1].load<1>((const hkUint32*)&childB);
		bits[1].setSplit8To32(raw[1]);

		hkIntVector iminA; iminA.setShiftRight32<4>(bits[0]);
		hkIntVector iminB; iminB.setShiftRight32<4>(bits[1]);
		hkIntVector imaxA; imaxA.setAnd(bits[0], hkcdStaticTree_Codec3Axis_v_mask);
		hkIntVector imaxB; imaxB.setAnd(bits[1], hkcdStaticTree_Codec3Axis_v_mask);

		hkVector4f minA; iminA.convertS32ToF32(minA); minA.mul(minA);
		hkVector4f maxA; imaxA.convertS32ToF32(maxA); maxA.mul(maxA);
		hkVector4f minB; iminB.convertS32ToF32(minB); minB.mul(minB);
		hkVector4f maxB; imaxB.convertS32ToF32(maxB); maxB.mul(maxB);

		aabbOutA.m_min.setAddMul(parent.m_min, extent, minA);
		aabbOutA.m_max.setSubMul(parent.m_max, extent, maxA);
		aabbOutB.m_min.setAddMul(parent.m_min, extent, minB);
		aabbOutB.m_max.setSubMul(parent.m_max, extent, maxB);
	}
};

// src: PDB 1.10.155
struct Codec3Axis4 : Codec3Axis
{
	unsigned char m_data;

	// src: PC_PDB_2019 0x1415e8c90
	__forceinline unsigned int isInternal() const { return m_data & 1; }

	// src: PC_PDB_2019 0x1415e5e70
	__forceinline int getDelta() const { return m_data & 0xfe; }
};

// src: PDB 1.10.155
struct Codec3Axis5 : Codec3Axis
{
	unsigned char m_hiData;
	unsigned char m_loData;

	// src: PC_PDB_2019 0x1415e8ca0
	__forceinline unsigned int isInternal() const { return m_hiData & 0x80; }

	// src: PC_PDB_2019 0x1415e5e60
	__forceinline int getData() const { return (m_hiData << 8) | m_loData; }

	__forceinline int getDelta() const { return (((m_hiData & 0x7f) << 8) | m_loData) * 2; }
};

// src: PDB 1.10.155
template<typename CodecType>
struct DynamicStorage
{
	typedef CodecType Codec;

	hkArray<CodecType, hkContainerHeapAllocator> m_nodes;

	__forceinline int getNumNodes() const { return m_nodes.getSize(); }

	__forceinline CodecType* getNode(int index) { return &m_nodes[index]; }
	__forceinline const CodecType* getNode(int index, bool useCache) const { (void)useCache; return &m_nodes[index]; }
};

// src: PDB 1.10.155
class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
{
};

// src: PDB 1.10.155
class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
{
};

// src: PDB 1.10.155
template<typename StorageType>
class Tree : public StorageType
{
public:
	typedef typename StorageType::Codec Codec;

	struct Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		hkAabb m_aabb;
		hkPadSpu<int> m_index;

		__forceinline Slot() {}
		__forceinline const Slot& operator=(const Slot& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			return *this;
		}
	};

	struct NodeContext : Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		const Codec* m_node;

		__forceinline NodeContext() {}
		__forceinline const NodeContext& operator=(const NodeContext& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			m_node = s.m_node;
			return *this;
		}
		__forceinline const Codec* operator->() const { return m_node; }
	};

	hkAabb m_domain;

	__forceinline bool isEmpty() const { return this->m_nodes.isEmpty(); }

	__forceinline void initializeRootContext(NodeContext& context, bool useCache) const
	{
		context.m_aabb = m_domain;
		context.m_node = this->m_nodes.begin();
		context.m_index = 0;
	}

	__forceinline void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const
	{
		children[0].m_index = context.m_index + 1;
		children[1].m_index = context.m_index + context.m_node->getDelta();
		children[0].m_node = this->getNode(children[0].m_index, useCache);
		children[1].m_node = this->getNode(children[1].m_index, useCache);
		Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
	}

	__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool useCache) const
	{
		context.m_index = slot.m_index;
		context.m_node = this->getNode(slot.m_index, useCache);
		context.m_aabb = slot.m_aabb;
	}

	__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
	{
		slot = context;
	}
};
} // namespace hkcdStaticTree

// src: PDB 1.10.155
template<typename ElementType>
class hkLocalArray : public hkArray<ElementType, hkContainerHeapAllocator>
{
public:
	ElementType* m_localMemory;
	int m_initialCapacity;
};

// src: PDB 1.10.155
struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		__forceinline void load(const float* parms)
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(parms);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(parms + 3);
			m_scale.zeroComponent<3>();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	struct Primitive
	{
		unsigned char m_indices[4];
	};

	struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			__forceinline unsigned int getFirstShared() const { return m_data >> 8; }
			__forceinline unsigned int getFirstLocal() const { return m_data & 0xff; }

			unsigned int m_data;
		};
		struct Primitives
		{
			__forceinline unsigned int getFirst() const { return m_data >> 8; }

			unsigned int m_data;
		};
		struct DataRuns
		{
			__forceinline unsigned int getFirst() const { return m_data >> 8; }

			unsigned int m_data;
		};

		float m_codecParms[6];
		unsigned int m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		unsigned char m_numPackedVertices;
		unsigned char m_numSharedIndices;
		unsigned short m_leafIndex;
		unsigned char m_page;
		unsigned char m_flags;
		unsigned char m_layerData;
		unsigned char m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	unsigned int m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<unsigned short, hkContainerHeapAllocator> m_sharedVerticesIndex;

	// src: PC_PDB_2019 0x1415e61d0
	__forceinline const Section& getLeafTree(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context) const
	{
		return m_sections[context.m_node->getData()];
	}
};

// src: PDB 1.10.155
template<typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

// src: PDB 1.10.155
struct hknpCompressedMeshShapeTreeDataRunData
{
	unsigned short m_data;
};

// src: PDB 1.10.155
struct hknpCompressedMeshShapeTreeDataRun
{
	hknpCompressedMeshShapeTreeDataRunData m_value;
	unsigned char m_index;
	unsigned char m_count;
};

// src: PDB 1.10.155
template<typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase
{
};

// src: PDB 1.10.155
template<>
struct hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> : hkcdStaticMeshTreeBase
{
	typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> MeshTreeType;

	struct Decoder
	{
		// src: PC_PDB_2019 0x141601ec0
		__forceinline void setSection(int sectionIndex, bool requireSectionTree)
		{
			if (sectionIndex != m_sectionIndex || (requireSectionTree && m_nodeSectionIndex != sectionIndex))
			{
				m_section = &m_mesh->m_sections[sectionIndex];
				m_nodeSectionIndex = requireSectionTree ? sectionIndex : -1;
				m_sectionIndex = sectionIndex;
				m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
				m_sharedVertices = m_mesh->m_sharedVertices.begin() + ((int)m_section->m_page << 16);
				m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
				m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
				m_firstSharedIndex = (int)m_section->m_sharedVertices.getFirstLocal();
				m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
				m_packedParms.load(m_section->m_codecParms);
				m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
			}
		}

		// src: PC_PDB_2019 0x141601db0
		__forceinline void setSection(const hkcdStaticMeshTreeBase::Section*& section)
		{
			const int sectionIndex = static_cast<int>(section - m_mesh->m_sections.begin());
			setSection(sectionIndex, true);
		}

		hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;
		hkcdStaticMeshTreeBase::CodecParameters m_packedParms;
		const MeshTreeType* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkcdStaticMeshTreeBase::Primitive* m_primitives;
		const unsigned int* m_packedVertices;
		const unsigned __int64* m_sharedVertices;
		const unsigned short* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
	};

	struct BaseBinaryQuery
	{
		// src: PC_PDB_2019 0x1415e4290
		__forceinline unsigned int enterSubTrees(const MeshTreeType& meshA, const hkcdStaticMeshTreeBase::Section*& sectionA, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext&, const MeshTreeType& meshB, const hkcdStaticMeshTreeBase::Section*& sectionB, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext&)
		{
			m_decoders[0].setSection(sectionA);
			m_decoders[1].setSection(sectionB);
			return 1;
		}

		// src: PC_PDB_2019 0x1415e8f10
		__forceinline void leaveSubTrees(const hkcdStaticMeshTreeBase::Section&, const MeshTreeType&, const hkcdStaticMeshTreeBase::Section&, const MeshTreeType&) const
		{
		}

		Decoder m_decoders[2];
	};

	hkArray<unsigned int, hkContainerHeapAllocator> m_packedVertices;
	hkArray<unsigned __int64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun, hkContainerHeapAllocator> m_primitiveDataRuns;
};

// src: PDB 1.10.155
struct hknpCompressedMeshShapeTree : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpBody;
struct hknpShape;
struct hknpShapeKeyMask;

// src: PDB 1.10.155
struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	unsigned __int64 m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<unsigned int> m_shapeIsScaled;
	hkPadSpu<unsigned int> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpCompressedMeshShape;
struct hknpShapeTagCodec;
struct hknpQueryFilterData;

namespace hknpCompressedMeshShapeInternals
{
// src: PDB 1.10.155
struct BaseBinaryQuery : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseBinaryQuery
{
	int m_bitsShiftA;
	int m_bitsShiftB;
};

// src: PDB 1.10.155
struct GetClosestPointsToMeshQueryBase : BaseBinaryQuery
{
	hknpCollisionQueryContext* m_queryContext;
	const hknpClosestPointsQuery* m_query;
	const hknpCompressedMeshShape* m_queryShape;
	const hknpShapeQueryInfo* m_queryShapeInfo;
	const hknpShapeTagCodec* m_queryShapeTagCodec;
	const hknpCompressedMeshShape* m_targetShape;
	const hknpShapeQueryInfo* m_targetShapeInfo;
	const hknpShapeTagCodec* m_targetShapeTagCodec;
	const hknpQueryFilterData* m_targetShapeFilterData;
	hkTransformf m_queryToTarget;
	hkTransformf m_targetToQuery;
	bool m_queryAndTargetSwapped;
	hknpCollisionQueryCollector* m_collector;

	// src: PC_PDB_2019 0x1415b7e50
	template<typename NodeContextType>
	void processLeaves(const NodeContextType& leafA, const NodeContextType& leafB);
};

// src: PDB 1.10.155
struct GetClosestPointsToMeshQueryUnscaled : GetClosestPointsToMeshQueryBase
{
	// src: PC_PDB_2019 0x1415e3930
	__forceinline hkSimdFloat32 distanceSquared(const hkAabb& aabbA, const hkAabb& aabbB) const
	{
		hkAabb aabbBinA;
		hkAabbUtil::calcAabb(m_targetToQuery, aabbB, aabbBinA);

		hkVector4f centerB;
		aabbBinA.getCenter(centerB);
		hkVector4f halfExtentsB;
		aabbBinA.getHalfExtents(halfExtentsB);

		hkAabb aabbSum;
		aabbSum.m_min.setSub(aabbA.m_min, halfExtentsB);
		aabbSum.m_max.setAdd(aabbA.m_max, halfExtentsB);

		hkVector4f closestPoint;
		closestPoint.setMax(aabbSum.m_min, centerB);
		closestPoint.setMin(aabbSum.m_max, closestPoint);
		return centerB.distanceToSquared(closestPoint);
	}

	template<typename NodeContextType>
	__forceinline unsigned int processNodes(const NodeContextType& a, const NodeContextType& b) const
	{
		hkSimdFloat32 maxDistanceSquared = m_collector->getEarlyOutThreshold();
		maxDistanceSquared.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), maxDistanceSquared);
		maxDistanceSquared = maxDistanceSquared * maxDistanceSquared;
		return distanceSquared(a.m_aabb, b.m_aabb).isLessEqual(maxDistanceSquared);
	}
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdTreeQueriesStacks
{
// src: PDB 1.10.155
template<int Size, typename ElementType>
struct Dynamic
{
	hkLocalArray<ElementType> m_stack;

	__forceinline int getSize() const { return m_stack.getSize(); }

	__forceinline ElementType& push()
	{
		return m_stack.expandOne();
	}

	__forceinline const ElementType& pop()
	{
		const ElementType& top = m_stack[m_stack.getSize() - 1];
		m_stack.popBack();
		return top;
	}
};
} // namespace hkcdTreeQueriesStacks

// src: PDB 1.10.155
template<template<int, typename> class StackTemplate, int StackSize, int Flags>
struct hkcdTreeQueries
{
	template<typename QueryType>
	struct UseTwoWayBinary
	{
		enum { Exist = 0 };
	};

	template<typename QueryType>
	struct IfProcessSelf
	{
		template<typename NodeContextType>
		__forceinline static unsigned int call(QueryType&, const NodeContextType&)
		{
			return 0;
		}
	};

	template<typename TreeA, typename TreeB>
	struct SlotPair
	{
		__forceinline SlotPair() {}
		__forceinline SlotPair(const typename TreeA::Slot& a, const typename TreeB::Slot& b) : m_nodeA(a), m_nodeB(b) {}

		typename TreeA::Slot m_nodeA;
		typename TreeB::Slot m_nodeB;
	};

	template<typename TreeA, typename TreeB, typename StackType, typename QueryType>
	static void binary(bool self, const TreeA& treeA, const TreeB& treeB, StackType& stackInstance, QueryType& query, const typename TreeA::NodeContext* rootContextA, const typename TreeB::NodeContext* rootContextB);

	template<typename QueriesType, int HasSubTreesA, int HasSubTreesB>
	struct BinaryTrampoline
	{
		template<typename TreeA, typename TreeB, typename StackType, typename QueryType>
		__forceinline static void processLeaves(bool self, const TreeA& treeA, const TreeB& treeB, StackType& stackInstance, QueryType& query, const typename TreeA::NodeContext& contextA, const typename TreeB::NodeContext& contextB)
		{
			const auto& sectionA = treeA.getLeafTree(contextA);
			const auto& sectionB = treeB.getLeafTree(contextB);
			processSubTrees(self, treeA, treeB, sectionA, sectionB, stackInstance, query, contextA, contextB);
		}

		template<typename TreeA, typename TreeB, typename SubTreeA, typename SubTreeB, typename StackType, typename QueryType>
		__forceinline static void processSubTrees(bool self, const TreeA& treeA, const TreeB& treeB, const SubTreeA& subTreeA, const SubTreeB& subTreeB, StackType& stackInstance, QueryType& query, const typename TreeA::NodeContext& contextA, const typename TreeB::NodeContext& contextB)
		{
			const SubTreeA* subTreeA_Addr = &subTreeA;
			const SubTreeB* subTreeB_Addr = &subTreeB;
			if (query.enterSubTrees(treeA, subTreeA_Addr, contextA, treeB, subTreeB_Addr, contextB))
				Forwarder<TreeA, TreeB, 1>::template forward<SubTreeA, SubTreeB, StackType, QueryType>(self, treeA, treeB, subTreeA, subTreeB, stackInstance, query, contextA, contextB);
			query.leaveSubTrees(subTreeA, treeA, subTreeB, treeB);
		}

		template<typename TreeA, typename TreeB, int Forward>
		struct Forwarder
		{
			template<typename SubTreeA, typename SubTreeB, typename StackType, typename QueryType>
			__forceinline static void forward(bool self, const TreeA&, const TreeB&, const SubTreeA& subTreeA, const SubTreeB& subTreeB, StackType& stackInstance, QueryType& query, const typename TreeA::NodeContext&, const typename TreeB::NodeContext&)
			{
				QueriesType::template binary<SubTreeA, SubTreeB, StackType, QueryType>(self, subTreeA, subTreeB, stackInstance, query, 0, 0);
			}
		};
	};
};

// src: PC_PDB_2019 0x141589220
template<> template<> void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::binary<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree, hkcdTreeQueriesStacks::Dynamic<64, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree> >, hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled>(bool self, const hknpCompressedMeshShapeTree& treeA, const hknpCompressedMeshShapeTree& treeB, hkcdTreeQueriesStacks::Dynamic<64, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree> >& stackInstance, hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled& query, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext* rootContextA, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext* rootContextB)
{
	typedef hknpCompressedMeshShapeTree TreeA;
	typedef hknpCompressedMeshShapeTree TreeB;
	typedef SlotPair<TreeA, TreeB> PairType;

	if ((treeA.isEmpty() | treeB.isEmpty()) != 0)
		return;

	const int stackBase = stackInstance.getSize();

	TreeA::NodeContext contextA;
	if (rootContextA) contextA = *rootContextA; else treeA.initializeRootContext(contextA, true);
	TreeB::NodeContext contextB;
	if (rootContextB) contextB = *rootContextB; else treeB.initializeRootContext(contextB, true);
	TreeA::Slot slotA; treeA.setSlotFromContext(contextA, slotA);
	TreeB::Slot slotB; treeB.setSlotFromContext(contextB, slotB);

	if (self || query.processNodes(contextA, contextB))
	{
		for (;;)
		{
			if (self && contextA.m_node == contextB.m_node)
			{
				if (contextA->isInternal())
				{
					TreeA::NodeContext children[2];
					treeA.fetchChildren(contextA, children, true);
					slotA = children[0];
					slotB = children[1];

					stackInstance.push() = PairType(slotB, slotB);

					if (query.processNodes(children[0], children[1]))
					{
						stackInstance.push() = PairType(slotA, slotB);
					}

					slotB = slotA;
					contextA = children[0];
					contextB = contextA;
					continue;
				}
				else if (IfProcessSelf<hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled>::call(query, contextA))
				{
					BinaryTrampoline<hkcdTreeQueries, 1, 1>::processLeaves(self, treeA, treeB, stackInstance, query, contextA, contextB);
				}
			}
			else if (contextA->isInternal())
			{
				TreeA::NodeContext childrenA[2];
				treeA.fetchChildren(contextA, childrenA, true);

				if (contextB->isInternal())
				{
					if (UseTwoWayBinary<hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled>::Exist)
					{
						hkVector4f extentsA;
						contextA.m_aabb.getExtents(extentsA);
						hkVector4f extentsB;
						contextB.m_aabb.getExtents(extentsB);
						if (extentsA.lengthSquared<3>() > extentsB.lengthSquared<3>())
							goto descendA;
						else
							goto descendB;
					}

					TreeB::NodeContext childrenB[2];
					treeB.fetchChildren(contextB, childrenB, true);

					const unsigned int c00 = query.processNodes(childrenA[0], childrenB[0]);
					const unsigned int c01 = query.processNodes(childrenA[0], childrenB[1]);
					const unsigned int c10 = query.processNodes(childrenA[1], childrenB[0]);
					const unsigned int c11 = query.processNodes(childrenA[1], childrenB[1]);

					TreeB::Slot slotsB0; treeB.setSlotFromContext(childrenB[0], slotsB0);
					TreeB::Slot slotsB1; treeB.setSlotFromContext(childrenB[1], slotsB1);

					if (c11)
					{
						stackInstance.push() = PairType(childrenA[1], slotsB1);
					}
					if (c10)
					{
						stackInstance.push() = PairType(childrenA[1], slotsB0);
					}
					if (c01)
					{
						stackInstance.push() = PairType(childrenA[0], slotsB1);
					}
					if (c00)
					{
						stackInstance.push() = PairType(childrenA[0], slotsB0);
					}
				}
				else
				{
				descendA:
					const unsigned int c0 = query.processNodes(childrenA[0], contextB);
					const unsigned int c1 = query.processNodes(childrenA[1], contextB);
					if (c1)
					{
						stackInstance.push() = PairType(childrenA[1], slotB);
					}
					if (c0)
					{
						stackInstance.push() = PairType(childrenA[0], slotB);
					}
				}
			}
			else if (contextB->isInternal())
			{
			descendB:
				TreeB::NodeContext childrenB[2];
				treeB.fetchChildren(contextB, childrenB, true);

				const unsigned int c0 = query.processNodes(contextA, childrenB[0]);
				const unsigned int c1 = query.processNodes(contextA, childrenB[1]);

				TreeB::Slot slotsB0; treeB.setSlotFromContext(childrenB[0], slotsB0);
				TreeB::Slot slotsB1; treeB.setSlotFromContext(childrenB[1], slotsB1);

				if (c1)
				{
					stackInstance.push() = PairType(slotA, slotsB1);
				}
				if (c0)
				{
					stackInstance.push() = PairType(slotA, slotsB0);
				}
			}
			else
			{
				BinaryTrampoline<hkcdTreeQueries, 1, 1>::processLeaves(self, treeA, treeB, stackInstance, query, contextA, contextB);
			}

			if (stackInstance.getSize() > stackBase)
			{
				const PairType& slotPair = stackInstance.pop();
				slotA = slotPair.m_nodeA;
				slotB = slotPair.m_nodeB;
				treeA.setContextFromSlot(slotA, contextA, true);
				treeB.setContextFromSlot(slotB, contextB, true);
			}
			else
			{
				break;
			}
		}
	}
}
}   // namespace ns_hkcdTreeQueries_binary_hknpCompressedMeshShape_4
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x1415c4e50
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1 compressed mesh shape AABB query (hknpCompressedMeshShape.cpp): every primitive of a section whose
// box overlaps the query AABB is reported, after the shape key mask and the collision filter, either as a key in an
// hkArray or as a full hit to a collector.

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
	public:

		hkUint8 m_pad0[0x60];
		hknpBodyId m_id;
};

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

// Masks of the first N bits of a shape key path.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

class hknpShape;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKeyPath(const hknpShapeKeyPath& other) : m_key(other.m_key), m_size(other.m_size) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
	hkAabb m_aabb;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hknpShapeKey m_shapeKey;
		hkUint32 m_shapeCollisionFilterInfo;
		hkUint64 m_shapeUserData;
	};

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	int m_hitResult;
};

class hknpCollisionQueryCollector
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void vf01();
		virtual void reset() = 0;
		virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpShape : public hkReferencedObject
{
	public:

		hkUint16 m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		float m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

// A bit per element: words, then the number of bits.
class hkBitFieldStandIn
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitFieldStandIn m_quadIsFlat;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

// The nibble mask {15, 15, 15, 0} of the compressed AABB codecs.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 3 bytes: 4 bits per side and axis relative to the parent, on a quadratic scale.
	struct Aabb3BytesCodec
	{
		// The packed nibbles widened to one int per axis.
		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}

		hkUint8 m_xyz[3];
	};

	// 3-byte AABB plus 8 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb4BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		__forceinline int getLeafData() const { return m_data >> 1; }

		__forceinline int getChildOffset() const { return m_data & 0xfe; }

		hkUint8 m_data;
	};

	// 3-byte AABB plus 16 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb5BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline int getLeafData() const { return (m_hiData << 8) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	struct Codec3Axis5 : public hkcdCompressedAabbCodecs::Aabb5BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		enum { IS_TWO_LEVEL = 0 };

		// A stacked node: its box and index.
		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// A node being visited: its box, index and address.
		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset();
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};
}

namespace hkcdTreeQueriesStacks
{
	// A traversal stack on hkLocalArray storage.
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// A packed run: offset in the upper 24 bits, count in the lower 8.
	struct Interval
	{
		__forceinline hkUint32 getOffset() const { return m_data >> 8; }
		__forceinline hkUint32 getCount() const { return m_data & 0xff; }

		hkUint32 m_data;
	};

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// One section: a small tree of primitives with its own vertex codec.
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		hkFloat32 m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		Interval m_sharedVertices;
		Interval m_primitives;
		Interval m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<Primitive> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
	enum { IS_TWO_LEVEL = 1 };

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;
};

class hknpCompressedMeshShapeKeyMask;

namespace hknpCompressedMeshShapeInternals
{
	// Decoding state shared by the single-shape queries: the current section, its vertex decoders and data.
	struct BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* findDataRun(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int lo = 0;
			int hi = m_section->m_dataRuns.getCount() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
	};

	__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
	{
		return body ? body->m_id : hknpBodyId::invalid();
	}

	// Adds one hit to the query's output: a shape-key array keeps only the key.
	__forceinline void addHit(hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits, const hknpCollisionResult& hit)
	{
		hits->pushBack(hit.m_hitBodyInfo.m_shapeKey);
	}

	__forceinline void addHit(hknpCollisionQueryCollector* collector, const hknpCollisionResult& hit)
	{
		collector->addHit(hit);
	}

	// Collects the primitives of a section that overlap an AABB.
	template <typename RESULT>
	struct AabbOverlaps : public BaseUnaryQuery
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves);

		__forceinline hkUint32 processLeaf(int primitiveIndex)
		{
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return 1;
			}

			hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1);
			int numShapes = 1;
			if (type == Primitive::QUAD && (!m_shape->m_quadIsFlat.getSize() || !m_shape->m_quadIsFlat.get(key >> 1)))
			{
				numShapes = 2;
			}

			for (int i = 0; i < numShapes; ++i, ++key)
			{
				const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
				if (mask && !mask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_mesh->m_bitsPerKey);

				if (m_queryContext->m_shapeTagCodec)
				{
					const hkUint16 shapeTag = findDataRun(primitiveIndex)->m_value;
					hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = 0;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_shape;
						targetInput.m_shapeKey = shapeKey;
						targetInput.m_shape = 0;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
						{
							continue;
						}
					}

					addHit(m_result, shapeKey, m_query->m_filterData, targetShapeFilterData);
				}
				else
				{
					addHit(m_result, shapeKey, hknpQueryFilterData(), hknpQueryFilterData());
				}
			}
			return 1;
		}

		// A shape-key array keeps only the key of each hit.
		__forceinline void addHit(hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits, hknpShapeKey shapeKey,
			const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetShapeFilterData)
		{
			hits->pushBack(shapeKey);
		}

		// A collector gets a full AABB-query result.
		__forceinline void addHit(hknpCollisionQueryCollector* collector, hknpShapeKey shapeKey,
			const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetShapeFilterData)
		{
			const hknpBody* targetBody = m_targetShapeInfo->m_body;
			hknpCollisionResult hit;
			hit.m_position.setZero();
			hit.m_normal.setZero();
			hit.m_fraction = 3.40282e38f;
			const hknpBody* queryBody = m_queryShapeInfo->m_body;
			hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
			hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
			hit.m_hitResult = 0;
			hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
			hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
			hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
			hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
			hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
			hit.m_hitBodyInfo.m_shapeKey = shapeKey;
			hit.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
			hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
			hit.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
			collector->addHit(hit);
		}

		__forceinline hkUint32 processLeaf(const NodeContext& leaf) { return processLeaf(leaf.m_node->getLeafData()); }

		__forceinline hkUint32 processLeafNmp(const NodeContext& leaf, hkAabb* nmp) { return processLeaf(leaf); }

		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_shape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		RESULT* m_result;
	};
}

typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > hkAabbOverlapsArrayQuery;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> hkAabbOverlapsCollectorQuery;

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	// Children are tested one by one through processNode unless the query tests both at once.
	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Default
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				return (query.template processNode<TREE>(children[0]) ? 1 : 0) | (query.template processNode<TREE>(children[1]) ? 2 : 0);
			}

			static __forceinline int getFirst(const QUERY& query) { return 0; }
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Default::call(query, children); }

		static __forceinline int getFirst(const QUERY& query) { return Default::getFirst(query); }
	};

	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY* m_query;
	};

	// Visits every leaf whose box overlaps the AABB.
	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context) const
		{
			return m_aabb.overlaps(context.m_aabb) != 0;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf) const
		{
			this->m_query->processLeaf(leaf);
		}

		hkAabb m_aabb;
	};

	// Visits every leaf whose box overlaps the AABB and shrinks the near-miss box around the boxes that miss it.
	template <typename QUERY>
	struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			return m_aabb.overlapsUpdateSmallestNonExtraHitAabb(context.m_aabb, m_nearMissAabb) != 0;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeafNmp(leaf, &m_nearMissAabb);
		}

		hkAabb m_aabb;
		hkAabb m_nearMissAabb;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	NodeContext context;
	tree.getRootContext(context);
	const int stackBase = stackInstance.getSize();
	if (!query.template processNode<TREE>(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;	// neither child overlaps: take the next slot from the stack
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
				{
					const int first = IfProcessChildren<QUERY, TREE>::getFirst(query);
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, 0>::processLeaf(tree, stackInstance, query, context);
		}

	popNode:
		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack5;

// src: PC_PDB_2019 0x1415c4e50
template void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkcdTreeQueriesDynamic::AabbOverlapsNearMissAabbWrapper<hkAabbOverlapsArrayQuery> >(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkcdTreeQueriesDynamic::AabbOverlapsNearMissAabbWrapper<hkAabbOverlapsArrayQuery>& query);
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_2
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415c5580
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_3 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1 compressed mesh shape AABB query (hknpCompressedMeshShape.cpp): every primitive of a section whose
// box overlaps the query AABB is reported, after the shape key mask and the collision filter, either as a key in an
// hkArray or as a full hit to a collector.

struct hknpBodyIdDiscriminant;
struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

// A body's index in the world's body array.
struct hknpBodyId : public hknpBodyIdBase
{
	__forceinline hknpBodyId() {}
	__forceinline explicit hknpBodyId(hkUint32 i) : hknpBodyIdBase(i) {}
	__forceinline hknpBodyId(hknpBodyIdBase b) : hknpBodyIdBase(b) {}
};

class hknpBody
{
	public:

		hkUint8 m_pad0[0x60];
		hknpBodyId m_id;
};

struct hknpMaterialIdDiscriminant;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;

// An index into the world's material library.
struct hknpMaterialId : public hknpMaterialIdBase
{
	__forceinline hknpMaterialId() {}
	__forceinline explicit hknpMaterialId(hkUint16 i) : hknpMaterialIdBase(i) {}
	__forceinline hknpMaterialId(hknpMaterialIdBase b) : hknpMaterialIdBase(b) {}
};
typedef hkUint32 hknpShapeKey;

// Masks of the first N bits of a shape key path.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

class hknpShape;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKeyPath(const hknpShapeKeyPath& other) : m_key(other.m_key), m_size(other.m_size) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
	hkAabb m_aabb;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		__forceinline void clear()
		{
			m_bodyId = hknpBodyId::invalid();
			m_shapeKey = 0xffffffff;
			m_shapeMaterialId = hknpMaterialId::invalid();
			m_shapeCollisionFilterInfo = 0;
			m_shapeUserData = 0;
		}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hknpShapeKey m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.clear();
		m_hitBodyInfo.clear();
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	int m_hitResult;
};

class hknpCollisionQueryCollector
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void vf01();
		virtual void reset() = 0;
		virtual void addHit(const hknpCollisionResult& hit) = 0;
};

// Shared hit reporting of the AABB queries (hknpAabbQueryUtil).
struct hknpAabbQueryUtil
{
	static __forceinline hknpBodyId getBodyId(const hknpBody* body)
	{
		return body ? body->m_id : hknpBodyId(hknpBodyId::invalid());
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody,
		hkUint32 shapeKey, hkArray<hkUint32, hkContainerHeapAllocator>* hits)
	{
		hits->pushBack(shapeKey);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody,
		hkUint32 shapeKey, hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
		hit.m_queryBodyInfo.m_bodyId = getBodyId(queryBody);
		hit.m_hitBodyInfo.m_bodyId = getBodyId(targetBody);
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		collector->addHit(hit);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryFilterData,
		const hknpBody* __restrict targetBody, hkUint32 shapeKey, const hknpQueryFilterData& targetFilterData,
		hkArray<hkUint32, hkContainerHeapAllocator>* hits)
	{
		hits->pushBack(shapeKey);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryFilterData,
		const hknpBody* __restrict targetBody, hkUint32 shapeKey, const hknpQueryFilterData& targetFilterData,
		hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
		hit.m_queryBodyInfo.m_bodyId = getBodyId(queryBody);
		hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
		hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
		hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
		hit.m_hitBodyInfo.m_bodyId = getBodyId(targetBody);
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
		hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
		hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
		collector->addHit(hit);
	}
};

class hknpShape : public hkReferencedObject
{
	public:

		hkUint16 m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		float m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

// A bit per element: words, then the number of bits.
class hkBitFieldStandIn
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitFieldStandIn m_quadIsFlat;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

// The nibble mask {15, 15, 15, 0} of the compressed AABB codecs.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 3 bytes: 4 bits per side and axis relative to the parent, on a quadratic scale.
	struct Aabb3BytesCodec
	{
		// The packed nibbles widened to one int per axis.
		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}

		hkUint8 m_xyz[3];
	};

	// 3-byte AABB plus 8 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb4BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		__forceinline int getLeafData() const { return m_data >> 1; }

		__forceinline int getChildOffset() const { return m_data & 0xfe; }

		hkUint8 m_data;
	};

	// 3-byte AABB plus 16 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb5BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline int getLeafData() const { return (m_hiData << 8) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	struct Codec3Axis5 : public hkcdCompressedAabbCodecs::Aabb5BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		enum { IS_TWO_LEVEL = 0 };

		// A stacked node: its box and index.
		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// A node being visited: its box, index and address.
		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset();
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};
}

namespace hkcdTreeQueriesStacks
{
	// A traversal stack on hkLocalArray storage.
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// A packed run: offset in the upper 24 bits, count in the lower 8.
	struct Interval
	{
		__forceinline hkUint32 getOffset() const { return m_data >> 8; }
		__forceinline hkUint32 getCount() const { return m_data & 0xff; }

		hkUint32 m_data;
	};

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// One section: a small tree of primitives with its own vertex codec.
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		hkFloat32 m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		Interval m_sharedVertices;
		Interval m_primitives;
		Interval m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<Primitive> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
	enum { IS_TWO_LEVEL = 1 };

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;
};

class hknpCompressedMeshShapeKeyMask;

namespace hknpCompressedMeshShapeInternals
{
	// Decoding state shared by the single-shape queries: the current section, its vertex decoders and data.
	struct BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* findDataRun(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int lo = 0;
			int hi = m_section->m_dataRuns.getCount() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
	};

	__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
	{
		return body ? body->m_id : hknpBodyId(hknpBodyId::invalid());
	}

	// Adds one hit to the query's output: a shape-key array keeps only the key.
	__forceinline void addHit(hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits, const hknpCollisionResult& hit)
	{
		hits->pushBack(hit.m_hitBodyInfo.m_shapeKey);
	}

	__forceinline void addHit(hknpCollisionQueryCollector* collector, const hknpCollisionResult& hit)
	{
		collector->addHit(hit);
	}

	// Collects the primitives of a section that overlap an AABB.
	template <typename RESULT>
	struct AabbOverlaps : public BaseUnaryQuery
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves);

		__forceinline hkUint32 processLeaf(int primitiveIndex)
		{
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return 1;
			}

			hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1);
			int numShapes = 1;
			if (type == Primitive::QUAD && (!m_shape->m_quadIsFlat.getSize() || !m_shape->m_quadIsFlat.get(key >> 1)))
			{
				numShapes = 2;
			}

			for (int i = 0; i < numShapes; ++i, ++key)
			{
				if (m_targetShapeInfo->m_shapeKeyMask && !m_targetShapeInfo->m_shapeKeyMask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_mesh->m_bitsPerKey);

				if (m_queryContext->m_shapeTagCodec)
				{
					const hkUint16 shapeTag = findDataRun(primitiveIndex)->m_value;
					hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = 0;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_shape;
						targetInput.m_shapeKey = shapeKey;
						targetInput.m_shape = 0;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
						{
							continue;
						}
					}

					addHit(m_result, shapeKey, targetShapeFilterData);
				}
				else
				{
					addHit(m_result, shapeKey);
				}
			}
			return 1;
		}

		// Reports one overlapping primitive to the query's output.
		__forceinline void addHit(RESULT* result, hknpShapeKey shapeKey, const hknpQueryFilterData& targetShapeFilterData)
		{
			hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_query->m_filterData, m_targetShapeInfo->m_body, shapeKey,
				targetShapeFilterData, result);
		}

		__forceinline void addHit(RESULT* result, hknpShapeKey shapeKey)
		{
			hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, result);
		}

		__forceinline hkUint32 processLeaf(const NodeContext& leaf) { return processLeaf(leaf.m_node->getLeafData()); }

		__forceinline hkUint32 processLeafNmp(const NodeContext& leaf, hkAabb* nmp) { return processLeaf(leaf); }

		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_shape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		RESULT* m_result;
	};
}

typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > hkAabbOverlapsArrayQuery;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> hkAabbOverlapsCollectorQuery;

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	// Children are tested one by one through processNode unless the query tests both at once.
	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Default
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				return (query.template processNode<TREE>(children[0]) ? 1 : 0) | (query.template processNode<TREE>(children[1]) ? 2 : 0);
			}

			static __forceinline int getFirst(const QUERY& query) { return 0; }
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Default::call(query, children); }

		static __forceinline int getFirst(const QUERY& query) { return Default::getFirst(query); }
	};

	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY* m_query;
	};

	// Visits every leaf whose box overlaps the AABB.
	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context) const
		{
			return m_aabb.overlaps(context.m_aabb) != 0;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf) const
		{
			this->m_query->processLeaf(leaf);
		}

		hkAabb m_aabb;
	};

	// Visits every leaf whose box overlaps the AABB and shrinks the near-miss box around the boxes that miss it.
	template <typename QUERY>
	struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			return m_aabb.overlapsUpdateSmallestNonExtraHitAabb(context.m_aabb, m_nearMissAabb) != 0;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeafNmp(leaf, &m_nearMissAabb);
		}

		hkAabb m_aabb;
		hkAabb m_nearMissAabb;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	NodeContext context;
	tree.getRootContext(context);
	const int stackBase = stackInstance.getSize();
	if (!query.template processNode<TREE>(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;	// neither child overlaps: take the next slot from the stack
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
				{
					const int first = IfProcessChildren<QUERY, TREE>::getFirst(query);
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, 0>::processLeaf(tree, stackInstance, query, context);
		}

	popNode:
		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack5;

// src: PC_PDB_2019 0x1415c5580
template void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkcdTreeQueriesDynamic::AabbOverlapsNearMissAabbWrapper<hkAabbOverlapsCollectorQuery> >(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkcdTreeQueriesDynamic::AabbOverlapsNearMissAabbWrapper<hkAabbOverlapsCollectorQuery>& query);
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_3
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415c5de0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_4 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1 compressed mesh shape AABB query (hknpCompressedMeshShape.cpp): every primitive of a section whose
// box overlaps the query AABB is reported, after the shape key mask and the collision filter, either as a key in an
// hkArray or as a full hit to a collector.

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
	public:

		hkUint8 m_pad0[0x60];
		hknpBodyId m_id;
};

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

// Masks of the first N bits of a shape key path.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

class hknpShape;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKeyPath(const hknpShapeKeyPath& other) : m_key(other.m_key), m_size(other.m_size) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
	hkAabb m_aabb;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hknpShapeKey m_shapeKey;
		hkUint32 m_shapeCollisionFilterInfo;
		hkUint64 m_shapeUserData;
	};

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	int m_hitResult;
};

class hknpCollisionQueryCollector
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void vf01();
		virtual void reset() = 0;
		virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpShape : public hkReferencedObject
{
	public:

		hkUint16 m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		float m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

// A bit per element: words, then the number of bits.
class hkBitFieldStandIn
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitFieldStandIn m_quadIsFlat;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

// The nibble mask {15, 15, 15, 0} of the compressed AABB codecs.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 3 bytes: 4 bits per side and axis relative to the parent, on a quadratic scale.
	struct Aabb3BytesCodec
	{
		// The packed nibbles widened to one int per axis.
		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}

		hkUint8 m_xyz[3];
	};

	// 3-byte AABB plus 8 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb4BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		__forceinline int getLeafData() const { return m_data >> 1; }

		__forceinline int getChildOffset() const { return m_data & 0xfe; }

		hkUint8 m_data;
	};

	// 3-byte AABB plus 16 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb5BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline int getLeafData() const { return (m_hiData << 8) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	struct Codec3Axis5 : public hkcdCompressedAabbCodecs::Aabb5BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		enum { IS_TWO_LEVEL = 0 };

		// A stacked node: its box and index.
		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// A node being visited: its box, index and address.
		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset();
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};
}

namespace hkcdTreeQueriesStacks
{
	// A traversal stack on hkLocalArray storage.
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// A packed run: offset in the upper 24 bits, count in the lower 8.
	struct Interval
	{
		__forceinline hkUint32 getOffset() const { return m_data >> 8; }
		__forceinline hkUint32 getCount() const { return m_data & 0xff; }

		hkUint32 m_data;
	};

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// One section: a small tree of primitives with its own vertex codec.
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		hkFloat32 m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		Interval m_sharedVertices;
		Interval m_primitives;
		Interval m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<Primitive> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
	enum { IS_TWO_LEVEL = 1 };

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;
};

class hknpCompressedMeshShapeKeyMask;

namespace hknpCompressedMeshShapeInternals
{
	// Decoding state shared by the single-shape queries: the current section, its vertex decoders and data.
	struct BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* findDataRun(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int lo = 0;
			int hi = m_section->m_dataRuns.getCount() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
	};

	__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
	{
		return body ? body->m_id : hknpBodyId::invalid();
	}

	// Adds one hit to the query's output: a shape-key array keeps only the key.
	__forceinline void addHit(hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits, const hknpCollisionResult& hit)
	{
		hits->pushBack(hit.m_hitBodyInfo.m_shapeKey);
	}

	__forceinline void addHit(hknpCollisionQueryCollector* collector, const hknpCollisionResult& hit)
	{
		collector->addHit(hit);
	}

	// Collects the primitives of a section that overlap an AABB.
	template <typename RESULT>
	struct AabbOverlaps : public BaseUnaryQuery
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves);

		__forceinline hkUint32 processLeaf(int primitiveIndex)
		{
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return 1;
			}

			hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1);
			int numShapes = 1;
			if (type == Primitive::QUAD && (!m_shape->m_quadIsFlat.getSize() || !m_shape->m_quadIsFlat.get(key >> 1)))
			{
				numShapes = 2;
			}

			for (int i = 0; i < numShapes; ++i, ++key)
			{
				if (m_targetShapeInfo->m_shapeKeyMask && !m_targetShapeInfo->m_shapeKeyMask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_mesh->m_bitsPerKey);

				if (m_queryContext->m_shapeTagCodec)
				{
					const hkUint16 shapeTag = findDataRun(primitiveIndex)->m_value;
					hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = 0;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_shape;
						targetInput.m_shapeKey = shapeKey;
						targetInput.m_shape = 0;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
						{
							continue;
						}
					}

					addHit(m_result, shapeKey, m_query->m_filterData, targetShapeFilterData);
				}
				else
				{
					addHit(m_result, shapeKey, hknpQueryFilterData(), hknpQueryFilterData());
				}
			}
			return 1;
		}

		// A shape-key array keeps only the key of each hit.
		__forceinline void addHit(hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits, hknpShapeKey shapeKey,
			const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetShapeFilterData)
		{
			hits->pushBack(shapeKey);
		}

		// A collector gets a full AABB-query result.
		__forceinline void addHit(hknpCollisionQueryCollector* collector, hknpShapeKey shapeKey,
			const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetShapeFilterData)
		{
			const hknpBody* targetBody = m_targetShapeInfo->m_body;
			hknpCollisionResult hit;
			hit.m_position.setZero();
			hit.m_normal.setZero();
			hit.m_fraction = 3.40282e38f;
			const hknpBody* queryBody = m_queryShapeInfo->m_body;
			hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
			hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
			hit.m_hitResult = 0;
			hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
			hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
			hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
			hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
			hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
			hit.m_hitBodyInfo.m_shapeKey = shapeKey;
			hit.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
			hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
			hit.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
			collector->addHit(hit);
		}

		__forceinline hkUint32 processLeaf(const NodeContext& leaf) { return processLeaf(leaf.m_node->getLeafData()); }

		__forceinline hkUint32 processLeafNmp(const NodeContext& leaf, hkAabb* nmp) { return processLeaf(leaf); }

		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_shape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		RESULT* m_result;
	};
}

typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > hkAabbOverlapsArrayQuery;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> hkAabbOverlapsCollectorQuery;

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	// Children are tested one by one through processNode unless the query tests both at once.
	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Default
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				return (query.template processNode<TREE>(children[0]) ? 1 : 0) | (query.template processNode<TREE>(children[1]) ? 2 : 0);
			}

			static __forceinline int getFirst(const QUERY& query) { return 0; }
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Default::call(query, children); }

		static __forceinline int getFirst(const QUERY& query) { return Default::getFirst(query); }
	};

	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY* m_query;
	};

	// Visits every leaf whose box overlaps the AABB.
	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context) const
		{
			return m_aabb.overlaps(context.m_aabb) != 0;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf) const
		{
			this->m_query->processLeaf(leaf);
		}

		hkAabb m_aabb;
	};

	// Visits every leaf whose box overlaps the AABB and shrinks the near-miss box around the boxes that miss it.
	template <typename QUERY>
	struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			return m_aabb.overlapsUpdateSmallestNonExtraHitAabb(context.m_aabb, m_nearMissAabb) != 0;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeafNmp(leaf, &m_nearMissAabb);
		}

		hkAabb m_aabb;
		hkAabb m_nearMissAabb;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	NodeContext context;
	tree.getRootContext(context);
	const int stackBase = stackInstance.getSize();
	if (!query.template processNode<TREE>(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;	// neither child overlaps: take the next slot from the stack
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
				{
					const int first = IfProcessChildren<QUERY, TREE>::getFirst(query);
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, 0>::processLeaf(tree, stackInstance, query, context);
		}

	popNode:
		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack5;

// src: PC_PDB_2019 0x1415c5de0
template void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkcdTreeQueriesDynamic::AabbOverlapsNoEarlyExitWrapper<hkAabbOverlapsArrayQuery> >(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkcdTreeQueriesDynamic::AabbOverlapsNoEarlyExitWrapper<hkAabbOverlapsArrayQuery>& query);
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_4
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415c6400
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_5 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1 compressed mesh shape AABB query (hknpCompressedMeshShape.cpp): every primitive of a section whose
// box overlaps the query AABB is reported, after the shape key mask and the collision filter, either as a key in an
// hkArray or as a full hit to a collector.

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

// A body's index in the world's body array.
struct hknpBodyId : public hknpBodyIdBase
{
	__forceinline hknpBodyId() {}
	__forceinline explicit hknpBodyId(hkUint32 i) : hknpBodyIdBase(i) {}
	__forceinline hknpBodyId(hknpBodyIdBase b) : hknpBodyIdBase(b.value()) {}
};

class hknpBody
{
	public:

		hkUint8 m_pad0[0x60];
		hknpBodyId m_id;
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;

// An index into the world's material library.
struct hknpMaterialId : public hknpMaterialIdBase
{
	__forceinline hknpMaterialId() {}
	__forceinline explicit hknpMaterialId(hkUint16 i) : hknpMaterialIdBase(i) {}
	__forceinline hknpMaterialId(hknpMaterialIdBase b) : hknpMaterialIdBase(b.value()) {}
};
typedef hkUint32 hknpShapeKey;

// Masks of the first N bits of a shape key path.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

class hknpShape;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKeyPath(const hknpShapeKeyPath& other) : m_key(other.m_key), m_size(other.m_size) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
	hkAabb m_aabb;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		__forceinline void clear()
		{
			m_bodyId = hknpBodyId::invalid();
			m_shapeKey = 0xffffffff;
			m_shapeMaterialId = hknpMaterialId::invalid();
			m_shapeCollisionFilterInfo = 0;
			m_shapeUserData = 0;
		}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hknpShapeKey m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.clear();
		m_hitBodyInfo.clear();
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	int m_hitResult;
};

class hknpCollisionQueryCollector
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void vf01();
		virtual void reset() = 0;
		virtual void addHit(const hknpCollisionResult& hit) = 0;
};

// Shared hit reporting of the AABB queries (hknpAabbQueryUtil).
struct hknpAabbQueryUtil
{
	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody,
		hkUint32 targetShapeKey, hkArray<hkUint32, hkContainerHeapAllocator>* hits)
	{
		hits->pushBack(targetShapeKey);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody,
		hkUint32 targetShapeKey, hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult result;
		result.m_queryType = hknpCollisionQueryType::QUERY_AABB;
		result.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id : hknpBodyId(hknpBodyId::invalid());
		result.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId(hknpBodyId::invalid());
		result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
		collector->addHit(result);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryShapeFilterData,
		const hknpBody* __restrict targetBody, hkUint32 targetShapeKey, const hknpQueryFilterData& targetShapeFilterData,
		hkArray<hkUint32, hkContainerHeapAllocator>* hits)
	{
		hits->pushBack(targetShapeKey);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryShapeFilterData,
		const hknpBody* __restrict targetBody, hkUint32 targetShapeKey, const hknpQueryFilterData& targetShapeFilterData,
		hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult result;
		result.m_queryType = hknpCollisionQueryType::QUERY_AABB;
		result.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id : hknpBodyId(hknpBodyId::invalid());
		result.m_queryBodyInfo.m_shapeMaterialId = queryShapeFilterData.m_materialId;
		result.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryShapeFilterData.m_collisionFilterInfo;
		result.m_queryBodyInfo.m_shapeUserData = queryShapeFilterData.m_userData;
		result.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId(hknpBodyId::invalid());
		result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
		result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
		result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
		result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
		collector->addHit(result);
	}
};

class hknpShape : public hkReferencedObject
{
	public:

		hkUint16 m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		float m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

// A bit per element: words, then the number of bits.
class hkBitFieldStandIn
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitFieldStandIn m_quadIsFlat;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

// The nibble mask {15, 15, 15, 0} of the compressed AABB codecs.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 3 bytes: 4 bits per side and axis relative to the parent, on a quadratic scale.
	struct Aabb3BytesCodec
	{
		// The packed nibbles widened to one int per axis.
		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}

		hkUint8 m_xyz[3];
	};

	// 3-byte AABB plus 8 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb4BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		__forceinline int getLeafData() const { return m_data >> 1; }

		__forceinline int getChildOffset() const { return m_data & 0xfe; }

		hkUint8 m_data;
	};

	// 3-byte AABB plus 16 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb5BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline int getLeafData() const { return (m_hiData << 8) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	struct Codec3Axis5 : public hkcdCompressedAabbCodecs::Aabb5BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		enum { IS_TWO_LEVEL = 0 };

		// A stacked node: its box and index.
		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// A node being visited: its box, index and address.
		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset();
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};
}

namespace hkcdTreeQueriesStacks
{
	// A traversal stack on hkLocalArray storage.
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// A packed run: offset in the upper 24 bits, count in the lower 8.
	struct Interval
	{
		__forceinline hkUint32 getOffset() const { return m_data >> 8; }
		__forceinline hkUint32 getCount() const { return m_data & 0xff; }

		hkUint32 m_data;
	};

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// One section: a small tree of primitives with its own vertex codec.
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		hkFloat32 m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		Interval m_sharedVertices;
		Interval m_primitives;
		Interval m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<Primitive> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
	enum { IS_TWO_LEVEL = 1 };

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;
};

class hknpCompressedMeshShapeKeyMask;

namespace hkcdSimdTree
{
	// Receives the leaves a SIMD tree query batches up.
	struct LeafCollector
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves) = 0;
	};
}

namespace hknpCompressedMeshShapeInternals
{
	// Decoding state shared by the single-shape queries: the current section, its vertex decoders and data.
	struct BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* findDataRun(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int lo = 0;
			int hi = m_section->m_dataRuns.getCount() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
	};

	// Collects the primitives of a section that overlap an AABB.
	template <typename RESULT>
	struct AabbOverlaps : public BaseUnaryQuery, public hkcdSimdTree::LeafCollector
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves);

		__forceinline hkUint32 processLeaf(int primitiveIndex)
		{
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return 1;
			}

			hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1);
			int numShapes = 1;
			if (type == Primitive::QUAD && (!m_targetShape->m_quadIsFlat.getSize() || !m_targetShape->m_quadIsFlat.get(key >> 1)))
			{
				numShapes = 2;
			}

			for (int i = 0; i < numShapes; ++i, ++key)
			{
				if (m_targetShapeInfo->m_shapeKeyMask && !m_targetShapeInfo->m_shapeKeyMask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_mesh->m_bitsPerKey);

				if (m_queryContext->m_shapeTagCodec)
				{
					const hkUint16 shapeTag = findDataRun(primitiveIndex)->m_value;
					hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, 0, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = 0;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_targetShape;
						targetInput.m_shapeKey = shapeKey;
						targetInput.m_shape = 0;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
						{
							continue;
						}
					}

					addHit(m_collector, shapeKey, targetShapeFilterData);
				}
				else
				{
					addHit(m_collector, shapeKey);
				}
			}
			return 1;
		}

		// Reports one overlapping primitive to the query's output.
		__forceinline void addHit(RESULT* result, hknpShapeKey shapeKey, const hknpQueryFilterData& targetShapeFilterData)
		{
			hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_query->m_filterData, m_targetShapeInfo->m_body, shapeKey,
				targetShapeFilterData, result);
		}

		__forceinline void addHit(RESULT* result, hknpShapeKey shapeKey)
		{
			hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, result);
		}

		__forceinline hkUint32 processLeaf(const NodeContext& leaf) { return processLeaf(leaf.m_node->getLeafData()); }

		__forceinline hkUint32 processLeafNmp(const NodeContext& leaf, hkAabb* nmp) { return processLeaf(leaf); }

		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkPadSpu<RESULT*> m_collector;
	};
}

typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > hkAabbOverlapsArrayQuery;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> hkAabbOverlapsCollectorQuery;

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	// Children are tested one by one through processNode unless the query tests both at once.
	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Default
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				return (query.template processNode<TREE>(children[0]) ? 1 : 0) | (query.template processNode<TREE>(children[1]) ? 2 : 0);
			}

			static __forceinline int getFirst(const QUERY& query) { return 0; }
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Default::call(query, children); }

		static __forceinline int getFirst(const QUERY& query) { return Default::getFirst(query); }
	};

	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY* m_query;
	};

	// Visits every leaf whose box overlaps the AABB.
	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context) const
		{
			return m_aabb.overlaps(context.m_aabb) != 0;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf) const
		{
			this->m_query->processLeaf(leaf);
		}

		hkAabb m_aabb;
	};

	// Visits every leaf whose box overlaps the AABB and shrinks the near-miss box around the boxes that miss it.
	template <typename QUERY>
	struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			return m_aabb.overlapsUpdateSmallestNonExtraHitAabb(context.m_aabb, m_nearMissAabb) != 0;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeafNmp(leaf, &m_nearMissAabb);
		}

		hkAabb m_aabb;
		hkAabb m_nearMissAabb;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	NodeContext context;
	tree.getRootContext(context);
	const int stackBase = stackInstance.getSize();
	if (!query.template processNode<TREE>(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;	// neither child overlaps: take the next slot from the stack
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
				{
					const int first = IfProcessChildren<QUERY, TREE>::getFirst(query);
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, 0>::processLeaf(tree, stackInstance, query, context);
		}

	popNode:
		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack5;

// src: PC_PDB_2019 0x1415c6400
template void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkcdTreeQueriesDynamic::AabbOverlapsNoEarlyExitWrapper<hkAabbOverlapsCollectorQuery> >(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkcdTreeQueriesDynamic::AabbOverlapsNoEarlyExitWrapper<hkAabbOverlapsCollectorQuery>& query);
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_5
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415d0820
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_24 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1 static AABB trees (hkcdStaticTree, hkcdStaticMeshTree) and their traversal (hkcdTreeQueries) as
// instantiated in hknpCompressedMeshShape.cpp for the two-level compressed mesh tree.

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

// The nibble mask {15, 15, 15, 0} of the compressed AABB codecs.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 3 bytes: 4 bits per side and axis relative to the parent, on a quadratic scale.
	struct Aabb3BytesCodec
	{
		// The packed nibbles widened to one int per axis.
		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}

		// The child's box inside its parent's.
		__forceinline void unpackScaled(const hkAabb& parent, hkVector4Parameter scale, hkAabb& aabbOut) const
		{
			hkIntVector data; loadBytes(data);
			hkVector4 minOffset, maxOffset; decompressOffsets(data, scale, minOffset, maxOffset);
			aabbOut.m_min.setAdd(parent.m_min, minOffset);
			aabbOut.m_max.setSub(parent.m_max, maxOffset);
		}

		__forceinline void unpack(const hkAabb& parent, hkAabb& aabbOut) const
		{
			hkVector4 scale; scale.setSub(parent.m_max, parent.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			unpackScaled(parent, scale, aabbOut);
		}

		hkUint8 m_xyz[3];
	};

	// 3-byte AABB plus 8 bits of data.
	struct Aabb4BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		hkUint8 m_data;
	};

	// 3-byte AABB plus 16 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb5BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline int getLeafData() const { return (m_hiData << 8) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	struct Codec3Axis5 : public hkcdCompressedAabbCodecs::Aabb5BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		enum { IS_TWO_LEVEL = 0 };

		// A stacked node: its box and index.
		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// A node being visited: its box, index and address.
		struct NodeContext : public Slot
		{
			const Node* m_node;
		};


		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset() * 2;
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			NodeContext& left = children[0];
			NodeContext& right = children[1];
			left.m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			left.m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			right.m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
			right.m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
		}

		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};
}

namespace hkcdTreeQueriesStacks
{
	// A traversal stack on hkLocalArray storage.
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// A packed run: offset in the upper 24 bits, count in the lower 8.
	struct Interval
	{
		__forceinline hkUint32 getOffset() const { return m_data >> 8; }
		__forceinline hkUint32 getCount() const { return m_data & 0xff; }

		hkUint32 m_data;
	};

	// One section: a small tree of primitives with its own vertex codec.
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		hkFloat32 m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		Interval m_sharedVertices;
		Interval m_primitives;
		Interval m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<hkUint32> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
	enum { IS_TWO_LEVEL = 1 };

	__forceinline const Section& getSection(const NodeContext& leaf) const { return m_sections[leaf.m_node->getLeafData()]; }

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeData
{
	void* m_vtable;
	hkUint32 m_memSizeAndRefCount;
	hknpCompressedMeshShapeTree m_meshTree;
};

struct hknpCompressedMeshShape
{
	void* m_vtable;
	hkUint32 m_memSizeAndRefCount;
	hkUint8 m_type;
	hkUint8 m_dispatchType;
	hkUint16 m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_shapeTagCodecType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	void* m_properties;
	hkUint32 m_shapeTagCodecInfo;
	hkUint32 m_numShapeKeys;
	hkAabb m_aabb;
	void* m_edgeWeldingMap;
	void* m_quadTree;
	hknpCompressedMeshShapeData* m_data;
};

// A shape key mask of a compressed mesh: the section bits (256 per section) then the node bits.
struct hknpCompressedMeshShapeKeyMask
{
	__forceinline bool isNodeEnabled(int nodeIndex) const
	{
		const hkUint32* nodeBits = &m_filter[m_shape->m_data->m_meshTree.m_sections.getSize() << 3];
		return ((nodeBits[nodeIndex / 32] >> (nodeIndex % 32)) & 1) != 0;
	}

	void* m_vtable;
	const hknpCompressedMeshShape* m_shape;
	hkArray<hkUint32> m_filter;
};

struct hknpCollisionQueryContext;
class hknpCollisionQueryCollector;

namespace hknpCompressedMeshShapeInternals
{
	// Query state shared by the single-shape queries: the section being decoded and the shape key mask.
	struct BaseUnaryQuery
	{
		// Called on a leaf of the mesh tree: false when the shape key mask disables it, else selects its section.
		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& tree, const hkcdStaticMeshTreeBase::Section*& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
		{
			if (m_shapeKeyMask && !m_shapeKeyMask->isNodeEnabled(leaf.m_index))
			{
				return 0;
			}
			const hkcdStaticMeshTreeBase::Section* sections = m_mesh->m_sections.begin();
			const int sectionIndex = (int)(subTree - sections);
			if (sectionIndex != m_sectionIndex || m_nodeSectionIndex != sectionIndex)
			{
				m_section = &m_mesh->m_sections[sectionIndex];
				m_nodeSectionIndex = sectionIndex;
				m_sectionIndex = sectionIndex;
				const hkcdStaticMeshTreeBase::Section& section = *m_section;
				m_packedVertices = m_mesh->m_packedVertices.begin() + section.m_firstPackedVertex;
				m_sharedVertices = &m_mesh->m_sharedVertices[section.m_page << 16];
				m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + section.m_sharedVertices.getOffset();
				m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + section.m_dataRuns.getOffset();
				m_firstSharedIndex = section.m_sharedVertices.getCount();
				m_primitives = m_mesh->m_primitives.begin() + section.m_primitives.getOffset();
				m_offset.load<4, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[0]);
				m_scale.load<3, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[3]);
				m_scale.zeroComponent<3>();
				m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getCount();

			}
			return 1;
		}

		hknpCollisionQueryContext* m_queryContext;
		const hknpCompressedMeshShape* m_shape;
		hkUint32 m_shapeTagFilter;
		hkUint32 m_numKeyBits;
		hkUint64 m_rootKey;
		hkVector4 m_offset;
		hkVector4 m_scale;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkUint32* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_shapeKeyBase;
		hkUint64 m_sectionKeyBase;
		hkUint64 m_primitiveKeyBase;
		const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
	};

	// Collects the keys of the primitives that overlap an AABB.
	template <typename RESULT>
	struct AabbOverlaps
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves);

		void* m_collector;
		BaseUnaryQuery m_base;
		RESULT* m_result;
	};
}

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	// Children are tested one by one through processNode unless the query tests both at once.
	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Default
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				const int first = 0;
				return (query.processNode(children[first]) ? 1 : 0) | (query.processNode(children[1 - first]) ? 2 : 0);
			}
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Default::call(query, children); }
	};

	// Leaves of a two-level tree (N = 1) are sub-trees walked with the same stack and query.
	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename BASE>
	struct UnaryTrampoline<BASE, 1>
	{
		template <typename TREE, typename SUBTREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			const SUBTREE* enteredTree = &subTree;
			if (query.enterSubTree(tree, enteredTree, leaf))
			{
				BASE::unary(*enteredTree, stackInstance, query);
			}
		}

		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			processSubTree(tree, tree.getSection(leaf), stackInstance, query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		template <typename TREE, typename SUBTREE, typename NODE_CONTEXT>
		__forceinline hkUint32 enterSubTree(const TREE& tree, const SUBTREE*& subTree, const NODE_CONTEXT& leaf) const
		{
			return m_query->m_base.enterSubTree(tree, subTree, leaf);
		}

		QUERY* m_query;
	};

	// Visits every leaf whose box overlaps the AABB.
	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context) const
		{
			return m_aabb.overlaps(context.m_aabb) != 0;
		}

		hkAabb m_aabb;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	NodeContext context;
	tree.getRootContext(context);
	const int stackBase = stackInstance.getSize();
	{
		const hkVector4 queryMin = query.m_aabb.m_min;
		const hkVector4 queryMax = query.m_aabb.m_max;
		hkVector4Comparison maxcomp = context.m_aabb.m_min.lessEqual(queryMax);
		hkVector4Comparison mincomp = queryMin.lessEqual(context.m_aabb.m_max);
		hkVector4Comparison both;
		both.setAnd(mincomp, maxcomp);
		if (!both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
		{
			return;
		}
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;
				case PROCESS_FIRST:
				{
					const int first = 0;
					context = children[first];
				}
				continue;
				case PROCESS_SECOND:
				{
					const int second = 1;
					context = children[second];
				}
				continue;
				case PROCESS_BOTH:
				{
					const int first = 0;
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, (TREE::IS_TWO_LEVEL ? 1 : 0)>::processLeaf(tree, stackInstance, query, context);
		}

	popNode:
		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack5;

typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > hkAabbOverlapsArrayQuery;
typedef hkcdTreeQueriesDynamic::AabbOverlapsNoEarlyExitWrapper<hkAabbOverlapsArrayQuery> hkNoEarlyExitArrayWrapper;

template <>
template <>
void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkNoEarlyExitArrayWrapper>(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkNoEarlyExitArrayWrapper& query);

// src: PC_PDB_2019 0x1415d0820
template void hkcdTreeQueriesDynamic::unary<hknpCompressedMeshShapeTree, hkcdDynamicStack5, hkNoEarlyExitArrayWrapper>(
	const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack5& stackInstance, hkNoEarlyExitArrayWrapper& query);
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_24
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415d0c30
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_25 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1 static AABB trees (hkcdStaticTree, hkcdStaticMeshTree) and their traversal (hkcdTreeQueries) as
// instantiated in hknpCompressedMeshShape.cpp for the two-level compressed mesh tree.

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

// The nibble mask {15, 15, 15, 0} of the compressed AABB codecs.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 3 bytes: 4 bits per side and axis relative to the parent, on a quadratic scale.
	struct Aabb3BytesCodec
	{
		// The packed nibbles widened to one int per axis.
		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}

		// The child's box inside its parent's.
		__forceinline void unpackScaled(const hkAabb& parent, hkVector4Parameter scale, hkAabb& aabbOut) const
		{
			hkIntVector data; loadBytes(data);
			hkVector4 minOffset, maxOffset; decompressOffsets(data, scale, minOffset, maxOffset);
			aabbOut.m_min.setAdd(parent.m_min, minOffset);
			aabbOut.m_max.setSub(parent.m_max, maxOffset);
		}

		__forceinline void unpack(const hkAabb& parent, hkAabb& aabbOut) const
		{
			hkVector4 scale; scale.setSub(parent.m_max, parent.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			unpackScaled(parent, scale, aabbOut);
		}

		hkUint8 m_xyz[3];
	};

	// 3-byte AABB plus 8 bits of data.
	struct Aabb4BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		hkUint8 m_data;
	};

	// 3-byte AABB plus 16 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb5BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline int getLeafData() const { return (m_hiData << 8) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	struct Codec3Axis5 : public hkcdCompressedAabbCodecs::Aabb5BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		enum { IS_TWO_LEVEL = 0 };

		// A stacked node: its box and index.
		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// A node being visited: its box, index and address.
		struct NodeContext : public Slot
		{
			const Node* m_node;
		};


		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset() * 2;
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			NodeContext& left = children[0];
			NodeContext& right = children[1];
			left.m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			left.m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			right.m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
			right.m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
		}

		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};
}

namespace hkcdTreeQueriesStacks
{
	// A traversal stack on hkLocalArray storage.
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// A packed run: offset in the upper 24 bits, count in the lower 8.
	struct Interval
	{
		__forceinline hkUint32 getOffset() const { return m_data >> 8; }
		__forceinline hkUint32 getCount() const { return m_data & 0xff; }

		hkUint32 m_data;
	};

	// One section: a small tree of primitives with its own vertex codec.
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		hkFloat32 m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		Interval m_sharedVertices;
		Interval m_primitives;
		Interval m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<hkUint32> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
	enum { IS_TWO_LEVEL = 1 };

	__forceinline const Section& getSection(const NodeContext& leaf) const { return m_sections[leaf.m_node->getLeafData()]; }

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeData
{
	void* m_vtable;
	hkUint32 m_memSizeAndRefCount;
	hknpCompressedMeshShapeTree m_meshTree;
};

struct hknpCompressedMeshShape
{
	void* m_vtable;
	hkUint32 m_memSizeAndRefCount;
	hkUint8 m_type;
	hkUint8 m_dispatchType;
	hkUint16 m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_shapeTagCodecType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	void* m_properties;
	hkUint32 m_shapeTagCodecInfo;
	hkUint32 m_numShapeKeys;
	hkAabb m_aabb;
	void* m_edgeWeldingMap;
	void* m_quadTree;
	hknpCompressedMeshShapeData* m_data;
};

// A shape key mask of a compressed mesh: the section bits (256 per section) then the node bits.
struct hknpCompressedMeshShapeKeyMask
{
	__forceinline bool isNodeEnabled(int nodeIndex) const
	{
		const hkUint32* nodeBits = &m_filter[m_shape->m_data->m_meshTree.m_sections.getSize() << 3];
		return ((nodeBits[nodeIndex / 32] >> (nodeIndex % 32)) & 1) != 0;
	}

	void* m_vtable;
	const hknpCompressedMeshShape* m_shape;
	hkArray<hkUint32> m_filter;
};

struct hknpCollisionQueryContext;
class hknpCollisionQueryCollector;

namespace hknpCompressedMeshShapeInternals
{
	// Query state shared by the single-shape queries: the section being decoded and the shape key mask.
	struct BaseUnaryQuery
	{
		// Called on a leaf of the mesh tree: false when the shape key mask disables it, else selects its section.
		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& tree, const hkcdStaticMeshTreeBase::Section*& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
		{
			if (m_shapeKeyMask && !m_shapeKeyMask->isNodeEnabled(leaf.m_index))
			{
				return 0;
			}
			const hkcdStaticMeshTreeBase::Section* sections = m_mesh->m_sections.begin();
			const int sectionIndex = (int)(subTree - sections);
			if (sectionIndex != m_sectionIndex || m_nodeSectionIndex != sectionIndex)
			{
				m_section = &m_mesh->m_sections[sectionIndex];
				m_nodeSectionIndex = sectionIndex;
				m_sectionIndex = sectionIndex;
				const hkcdStaticMeshTreeBase::Section& section = *m_section;
				m_packedVertices = m_mesh->m_packedVertices.begin() + section.m_firstPackedVertex;
				m_sharedVertices = &m_mesh->m_sharedVertices[section.m_page << 16];
				m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + section.m_sharedVertices.getOffset();
				m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + section.m_dataRuns.getOffset();
				m_firstSharedIndex = section.m_sharedVertices.getCount();
				m_primitives = m_mesh->m_primitives.begin() + section.m_primitives.getOffset();
				m_offset.load<4, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[0]);
				m_scale.load<3, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[3]);
				m_scale.zeroComponent<3>();
				m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getCount();

			}
			return 1;
		}

		hknpCollisionQueryContext* m_queryContext;
		const hknpCompressedMeshShape* m_shape;
		hkUint32 m_shapeTagFilter;
		hkUint32 m_numKeyBits;
		hkUint64 m_rootKey;
		hkVector4 m_offset;
		hkVector4 m_scale;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkUint32* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_shapeKeyBase;
		hkUint64 m_sectionKeyBase;
		hkUint64 m_primitiveKeyBase;
		const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
	};

	// Collects the keys of the primitives that overlap an AABB.
	template <typename RESULT>
	struct AabbOverlaps
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves);

		void* m_collector;
		BaseUnaryQuery m_base;
		RESULT* m_result;
	};
}

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	// Children are tested one by one through processNode unless the query tests both at once.
	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Default
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				const int first = 0;
				return (query.processNode(children[first]) ? 1 : 0) | (query.processNode(children[1 - first]) ? 2 : 0);
			}
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Default::call(query, children); }
	};

	// Leaves of a two-level tree (N = 1) are sub-trees walked with the same stack and query.
	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename BASE>
	struct UnaryTrampoline<BASE, 1>
	{
		template <typename TREE, typename SUBTREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			const SUBTREE* enteredTree = &subTree;
			if (query.enterSubTree(tree, enteredTree, leaf))
			{
				BASE::unary(*enteredTree, stackInstance, query);
			}
		}

		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			processSubTree(tree, tree.getSection(leaf), stackInstance, query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		template <typename TREE, typename SUBTREE, typename NODE_CONTEXT>
		__forceinline hkUint32 enterSubTree(const TREE& tree, const SUBTREE*& subTree, const NODE_CONTEXT& leaf) const
		{
			return m_query->m_base.enterSubTree(tree, subTree, leaf);
		}

		QUERY* m_query;
	};

	// Visits every leaf whose box overlaps the AABB.
	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context) const
		{
			return m_aabb.overlaps(context.m_aabb) != 0;
		}

		hkAabb m_aabb;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	NodeContext context;
	tree.getRootContext(context);
	const int stackBase = stackInstance.getSize();
	{
		const hkVector4 queryMin = query.m_aabb.m_min;
		const hkVector4 queryMax = query.m_aabb.m_max;
		hkVector4Comparison maxcomp = context.m_aabb.m_min.lessEqual(queryMax);
		hkVector4Comparison mincomp = queryMin.lessEqual(context.m_aabb.m_max);
		hkVector4Comparison both;
		both.setAnd(mincomp, maxcomp);
		if (!both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
		{
			return;
		}
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;
				case PROCESS_FIRST:
				{
					const int first = 0;
					context = children[first];
				}
				continue;
				case PROCESS_SECOND:
				{
					const int second = 1;
					context = children[second];
				}
				continue;
				case PROCESS_BOTH:
				{
					const int first = 0;
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, (TREE::IS_TWO_LEVEL ? 1 : 0)>::processLeaf(tree, stackInstance, query, context);
		}

	popNode:
		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack5;

typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> hkAabbOverlapsArrayQuery;
typedef hkcdTreeQueriesDynamic::AabbOverlapsNoEarlyExitWrapper<hkAabbOverlapsArrayQuery> hkNoEarlyExitArrayWrapper;

template <>
template <>
void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkNoEarlyExitArrayWrapper>(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkNoEarlyExitArrayWrapper& query);

// src: PC_PDB_2019 0x1415d0c30
template void hkcdTreeQueriesDynamic::unary<hknpCompressedMeshShapeTree, hkcdDynamicStack5, hkNoEarlyExitArrayWrapper>(
	const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack5& stackInstance, hkNoEarlyExitArrayWrapper& query);
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_25
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415dbfd0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeInternals_AabbOverlaps_addLeaves_hknpCompressedMeshShape_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1 compressed mesh shape AABB query (hknpCompressedMeshShape.cpp): every primitive of a section whose
// box overlaps the query AABB is reported, after the shape key mask and the collision filter, either as a key in an
// hkArray or as a full hit to a collector.

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
	public:

		hkUint8 m_pad0[0x60];
		hknpBodyId m_id;
};

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

// Masks of the first N bits of a shape key path.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

class hknpShape;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKeyPath(const hknpShapeKeyPath& other) : m_key(other.m_key), m_size(other.m_size) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
	hkAabb m_aabb;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() { clear(); }

		__forceinline void clear()
		{
			m_bodyId = hknpBodyId::invalid();
			m_shapeKey = 0xffffffff;
			m_shapeMaterialId = hknpMaterialId::invalid();
			m_shapeCollisionFilterInfo = 0;
			m_shapeUserData = 0;
		}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hknpShapeKey m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.clear();
		m_hitBodyInfo.clear();
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	int m_hitResult;
};

class hknpCollisionQueryCollector
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void vf01();
		virtual void reset() = 0;
		virtual void addHit(const hknpCollisionResult& hit) = 0;
};

// Shared hit reporting of the AABB queries (hknpAabbQueryUtil).
struct hknpAabbQueryUtil
{
	static __forceinline hknpBodyId getBodyId(const hknpBody* body)
	{
		return body ? body->m_id : hknpBodyId::invalid();
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody,
		hkUint32 shapeKey, hkArray<hkUint32, hkContainerHeapAllocator>* hits)
	{
		hits->pushBack(shapeKey);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody,
		hkUint32 shapeKey, hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
		hit.m_queryBodyInfo.m_bodyId = getBodyId(queryBody);
		hit.m_hitBodyInfo.m_bodyId = getBodyId(targetBody);
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		collector->addHit(hit);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryFilterData,
		const hknpBody* __restrict targetBody, hkUint32 shapeKey, const hknpQueryFilterData& targetFilterData,
		hkArray<hkUint32, hkContainerHeapAllocator>* hits)
	{
		hits->pushBack(shapeKey);
	}

	static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryFilterData,
		const hknpBody* __restrict targetBody, hkUint32 shapeKey, const hknpQueryFilterData& targetFilterData,
		hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
		hit.m_queryBodyInfo.m_bodyId = getBodyId(queryBody);
		hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
		hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
		hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
		hit.m_hitBodyInfo.m_bodyId = getBodyId(targetBody);
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
		hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
		hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
		collector->addHit(hit);
	}
};

class hknpShape : public hkReferencedObject
{
	public:

		hkUint16 m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		float m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

// A bit per element: words, then the number of bits.
class hkBitFieldStandIn
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitFieldStandIn m_quadIsFlat;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

// The nibble mask {15, 15, 15, 0} of the compressed AABB codecs.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 3 bytes: 4 bits per side and axis relative to the parent, on a quadratic scale.
	struct Aabb3BytesCodec
	{
		// The packed nibbles widened to one int per axis.
		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}

		hkUint8 m_xyz[3];
	};

	// 3-byte AABB plus 8 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb4BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		__forceinline int getLeafData() const { return m_data >> 1; }

		__forceinline int getChildOffset() const { return m_data & 0xfe; }

		hkUint8 m_data;
	};

	// 3-byte AABB plus 16 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb5BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline int getLeafData() const { return (m_hiData << 8) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	struct Codec3Axis5 : public hkcdCompressedAabbCodecs::Aabb5BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		enum { IS_TWO_LEVEL = 0 };

		// A stacked node: its box and index.
		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// A node being visited: its box, index and address.
		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset();
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};
}

namespace hkcdTreeQueriesStacks
{
	// A traversal stack on hkLocalArray storage.
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// A packed run: offset in the upper 24 bits, count in the lower 8.
	struct Interval
	{
		__forceinline hkUint32 getOffset() const { return m_data >> 8; }
		__forceinline hkUint32 getCount() const { return m_data & 0xff; }

		hkUint32 m_data;
	};

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// One section: a small tree of primitives with its own vertex codec.
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		hkFloat32 m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		Interval m_sharedVertices;
		Interval m_primitives;
		Interval m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<Primitive> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
	enum { IS_TWO_LEVEL = 1 };

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;
};

class hknpCompressedMeshShapeKeyMask;

namespace hknpCompressedMeshShapeInternals
{
	// Decoding state shared by the single-shape queries: the current section, its vertex decoders and data.
	struct BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* findDataRun(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int lo = 0;
			int hi = m_section->m_dataRuns.getCount() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		// Selects the section a leaf belongs to and the decoding data of that section.
		__forceinline void setSection(int sectionIndex)
		{
			m_section = &m_mesh->m_sections[sectionIndex];
			m_nodeSectionIndex = sectionIndex;
			m_sectionIndex = sectionIndex;
			const hkcdStaticMeshTreeBase::Section& section = *m_section;
			m_packedVertices = m_mesh->m_packedVertices.begin() + section.m_firstPackedVertex;
			m_sharedVertices = &m_mesh->m_sharedVertices[section.m_page << 16];
			m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + section.m_sharedVertices.getOffset();
			m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + section.m_dataRuns.getOffset();
			m_firstSharedIndex = section.m_sharedVertices.getCount();
			m_primitives = m_mesh->m_primitives.begin() + section.m_primitives.getOffset();
			m_decoder.m_offset.load<4, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[0]);
			m_decoder.m_scale.load<3, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[3]);
			m_decoder.m_scale.zeroComponent<3>();
			m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getCount();
		}

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
	};

	__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
	{
		return body ? body->m_id : hknpBodyId::invalid();
	}

	// Adds one hit to the query's output: a shape-key array keeps only the key.
	__forceinline void addHit(hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits, const hknpCollisionResult& hit)
	{
		hits->pushBack(hit.m_hitBodyInfo.m_shapeKey);
	}

	__forceinline void addHit(hknpCollisionQueryCollector* collector, const hknpCollisionResult& hit)
	{
		collector->addHit(hit);
	}

	// Collects the primitives of a section that overlap an AABB.
	template <typename RESULT>
	struct AabbOverlaps : public BaseUnaryQuery
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves);

		__forceinline hkUint32 processLeaf(int primitiveIndex)
		{
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return 1;
			}

			hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1);
			int numShapes = 1;
			if (type == Primitive::QUAD && (!m_shape->m_quadIsFlat.getSize() || !m_shape->m_quadIsFlat.get(key >> 1)))
			{
				numShapes = 2;
			}

			for (int i = 0; i < numShapes; ++i, ++key)
			{
				if (m_targetShapeInfo->m_shapeKeyMask && !m_targetShapeInfo->m_shapeKeyMask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_mesh->m_bitsPerKey);

				if (m_queryContext->m_shapeTagCodec)
				{
					const hkUint16 shapeTag = findDataRun(primitiveIndex)->m_value;
					hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = 0;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_shape;
						targetInput.m_shapeKey = shapeKey;
						targetInput.m_shape = 0;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
						{
							continue;
						}
					}

					addHit(m_result, shapeKey, targetShapeFilterData);
				}
				else
				{
					addHit(m_result, shapeKey);
				}
			}
			return 1;
		}

		// Reports one overlapping primitive to the query's output.
		__forceinline void addHit(RESULT* result, hknpShapeKey shapeKey, const hknpQueryFilterData& targetShapeFilterData)
		{
			hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_query->m_filterData, m_targetShapeInfo->m_body, shapeKey,
				targetShapeFilterData, result);
		}

		__forceinline void addHit(RESULT* result, hknpShapeKey shapeKey)
		{
			hknpAabbQueryUtil::addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, result);
		}

		__forceinline hkUint32 processLeaf(const NodeContext& leaf) { return processLeaf(leaf.m_node->getLeafData()); }

		__forceinline hkUint32 processLeafNmp(const NodeContext& leaf, hkAabb* nmp) { return processLeaf(leaf); }

		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_shape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		RESULT* m_result;
	};

	template <typename RESULT>
	void AabbOverlaps<RESULT>::addLeaves(const hkUint32* leaves, int numLeaves)
	{
		for (int i = 0; i < numLeaves; ++i)
		{
			const hkUint32 leaf = leaves[i];
			const int sectionIndex = leaf >> 8;
			const int primitiveIndex = (leaf >> 1) & 0x7f;
			if (sectionIndex != m_sectionIndex || m_nodeSectionIndex != sectionIndex)
			{
				setSection(sectionIndex);
			}
			processLeaf(primitiveIndex);
		}
	}
}

typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > hkAabbOverlapsArrayQuery;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> hkAabbOverlapsCollectorQuery;

// src: PC_PDB_2019 0x1415dbfd0
template void hkAabbOverlapsCollectorQuery::addLeaves(const hkUint32* leaves, int numLeaves);
}   // namespace ns_hknpCompressedMeshShapeInternals_AabbOverlaps_addLeaves_hknpCompressedMeshShape_2
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
