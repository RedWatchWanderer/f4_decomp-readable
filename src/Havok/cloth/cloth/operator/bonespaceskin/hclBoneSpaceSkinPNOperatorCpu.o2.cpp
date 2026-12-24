// Functions of Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinPNOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e63420
namespace ns_hclBoneSpaceSkinPNOperator_ctor_void {
extern "C" {
    extern void* hclBoneSpaceSkinPNOperator_vftable[];
    void __fastcall hclBoneSpaceSkinOperator_ctor(void* p, uint32_t id);
    void __fastcall hkStringPtr_operator_assign_char(void* dst, const char* s);
}

struct _141e63420_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141e63420_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141e63420_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x80];
    _141e63420_Base(uint32_t id) { hclBoneSpaceSkinOperator_ctor(this, id); }
};

struct _141e63420_Mid : public _141e63420_Base {
    _141e63420_Mid(uint32_t id) : _141e63420_Base(id) {
        vtbl = hclBoneSpaceSkinPNOperator_vftable;
    }
};

struct _141e63420_Op : public _141e63420_Mid {
    _141e63420_Arr a1;
    _141e63420_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141e63420_Op();
};

_141e63420_Op::_141e63420_Op() : _141e63420_Mid(0x13) {
    hkStringPtr_operator_assign_char(nameSlot, "Bone-Space Skin Operator (PN)");
}
}   // namespace ns_hclBoneSpaceSkinPNOperator_ctor_void

// @f4 0x141e63490
namespace ns_hclBoneSpaceSkinPNOperator_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern void* hclBoneSpaceSkinPNOperator_vftable[];
struct Owner {void* vtable;unsigned long long unk008; unsigned long long unk010; unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088;  ArrayStorage first,second;void hclBoneSpaceSkinOperator_dtor();void hclBoneSpaceSkinPNOperator_dtor();};
void Owner::hclBoneSpaceSkinPNOperator_dtor(){vtable=hclBoneSpaceSkinPNOperator_vftable;second.release(512);first.release(384);hclBoneSpaceSkinOperator_dtor();}
}   // namespace ns_hclBoneSpaceSkinPNOperator_dtor

// @f4 0x141e63550
namespace ns_hclBoneSpaceSkinPNOperator_spuElfsSupported {
class hclBoneSpaceSkinPNOperator;

unsigned int hclBoneSpaceSkinPNOperator_spuElfsSupported(const hclBoneSpaceSkinPNOperator*)
{
    return 0x1u;
}
}   // namespace ns_hclBoneSpaceSkinPNOperator_spuElfsSupported

// @f4 0x141e63560
namespace ns_hclBoneSpaceSkinPNOperator_spuSupported {
unsigned char* hclBoneSpaceSkinPNOperator_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace ns_hclBoneSpaceSkinPNOperator_spuSupported

// @f4 0x141e63570
namespace ns_hclBoneSpaceSkinPNOperator_getBufferUsage {
extern "C" void hclBoneSpaceDeformer_flagVerticesWritten(void* self, void* arg, uint32_t count, uint32_t flag);

extern "C" void hclBoneSpaceSkinPNOperator_getBufferUsage(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    hclBoneSpaceDeformer_flagVerticesWritten(p + 0x38, arg, *reinterpret_cast<uint32_t*>(p + 0x30), 0);
    hclBoneSpaceDeformer_flagVerticesWritten(p + 0x38, arg, *reinterpret_cast<uint32_t*>(p + 0x30), 1);
}
}   // namespace ns_hclBoneSpaceSkinPNOperator_getBufferUsage

// @f4 0x141e635c0
namespace ns_hclBoneSpaceSkinPNOperator_executeCpu {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMonitorStream_m_instance;

struct MonitorStream
{
    uint64_t unk00;
    char* end;
    uint64_t unk10;
    char* capacityEnd;
};

struct SkinParams
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    char hasNormals;
    char unk21;
    uint16_t unk22;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    char hasTangents;
};

struct Skinner;

void hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNOperatorCpu(Skinner* self, void* bones, void* output, SkinParams* params);
void hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNOperatorCpu_2(Skinner* self, void* bones, void* output, SkinParams* params);
void hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNOperatorCpu_3(Skinner* self, void* bones, void* output, SkinParams* params);
void hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNOperatorCpu_4(Skinner* self, void* bones, void* output, SkinParams* params);
void hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNOperatorCpu_5(Skinner* self, void* bones, void* output, SkinParams* params);
void hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNOperatorCpu_6(Skinner* self, void* bones, void* output, SkinParams* params);

struct Skinner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    void* indexedBones;
    int numIndices;
    uint32_t unk9c;
    void* bones;

    void hclBoneSpaceSkinPNOperator_executeCpu(void* output, SkinParams* params);
};

struct TimerCommand
{
    const char* m_commandAndMonitor;
    uint32_t m_time0;

    void setTime()
    {
        m_time0 = (uint32_t)__rdtsc();
    }
};

struct TimeBlock
{
    static void Mark(MonitorStream& stream, const char* name)
    {
        if (stream.end < stream.capacityEnd)
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(stream.end);
            h->m_commandAndMonitor = name;
            h->setTime();
            stream.end = (char*)(h + 1);
        }
    }
};

void Skinner::hclBoneSpaceSkinPNOperator_executeCpu(void* output, SkinParams* params)
{
    MonitorStream& stream = *(MonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    TimeBlock::Mark(stream, "TtBone-Space Skin (PN)");

    int mode = ((params->hasNormals & 1) << 4) + (params->hasTangents & 1);
    if (numIndices > 0)
    {
        switch (mode)
        {
        case 0x10:
            hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNOperatorCpu_3(this, indexedBones, output, params);
            break;
        case 0x11:
            hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNOperatorCpu_2(this, indexedBones, output, params);
            break;
        default:
            hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNOperatorCpu(this, indexedBones, output, params);
            break;
        }
    }
    else
    {
        switch (mode)
        {
        case 0x10:
            hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNOperatorCpu_6(this, bones, output, params);
            break;
        case 0x11:
            hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNOperatorCpu_5(this, bones, output, params);
            break;
        default:
            hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNOperatorCpu_4(this, bones, output, params);
            break;
        }
    }

    TimeBlock::Mark(stream, "Et");
}
}   // namespace ns_hclBoneSpaceSkinPNOperator_executeCpu

// @f4 0x141e63770
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNOperatorCpu {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (positions and packed normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are packed.
	struct PackedBlockData
	{
		static __forceinline void unpackNormal(const hkPackedVector3& packed, hkVector4f& normalOut)
		{
			packed.unpack(normalOut);
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockPN
	{
		hkVector4f m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BLEND_ENTRIES = 4 };
		hkUint16 m_vertexIndices[4];
		hkUint16 m_boneIndices[16];
		hkUint8 m_padding[8];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e63770
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockPN, hclNSBoneSpaceDeformer::PackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::FourBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockPN* currentBlendValues, const hclBoneSpaceDeformer::FourBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::FourBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::PackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkPackedVector3* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNOperatorCpu
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e63910
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNOperatorCpu_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (positions and packed normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are packed.
	struct PackedBlockData
	{
		static __forceinline void unpackNormal(const hkPackedVector3& packed, hkVector4f& normalOut)
		{
			packed.unpack(normalOut);
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockPN
	{
		hkVector4f m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BLEND_ENTRIES = 3 };
		hkUint16 m_vertexIndices[5];
		hkUint16 m_boneIndices[15];
		hkUint8 m_padding[8];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e63910
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockPN, hclNSBoneSpaceDeformer::PackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockPN* currentBlendValues, const hclBoneSpaceDeformer::ThreeBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::ThreeBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::PackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkPackedVector3* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNOperatorCpu_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e63ab0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNOperatorCpu_3 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (positions and packed normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are packed.
	struct PackedBlockData
	{
		static __forceinline void unpackNormal(const hkPackedVector3& packed, hkVector4f& normalOut)
		{
			packed.unpack(normalOut);
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockPN
	{
		hkVector4f m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BLEND_ENTRIES = 2 };
		hkUint16 m_vertexIndices[8];
		hkUint16 m_boneIndices[16];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e63ab0
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockPN, hclNSBoneSpaceDeformer::PackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::TwoBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockPN* currentBlendValues, const hclBoneSpaceDeformer::TwoBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::TwoBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::PackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkPackedVector3* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNOperatorCpu_3
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e645b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNOperatorCpu_10 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (unpacked positions and normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are already unpacked.
	struct UnpackedBlockData
	{
		static __forceinline void unpackNormal(const hkVector4f& packed, hkVector4f& normalOut)
		{
			normalOut = packed;
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BLEND_ENTRIES = 4 };
		hkUint16 m_vertexIndices[4];
		hkUint16 m_boneIndices[16];
		hkUint8 m_padding[8];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e645b0
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::FourBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPN* currentBlendValues, const hclBoneSpaceDeformer::FourBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::FourBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkVector4f* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNOperatorCpu_10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e64720
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNOperatorCpu_11 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (unpacked positions and normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are already unpacked.
	struct UnpackedBlockData
	{
		static __forceinline void unpackNormal(const hkVector4f& packed, hkVector4f& normalOut)
		{
			normalOut = packed;
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BLEND_ENTRIES = 3 };
		hkUint16 m_vertexIndices[5];
		hkUint16 m_boneIndices[15];
		hkUint8 m_padding[8];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e64720
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPN* currentBlendValues, const hclBoneSpaceDeformer::ThreeBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::ThreeBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkVector4f* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNOperatorCpu_11
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e64890
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNOperatorCpu_12 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (unpacked positions and normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are already unpacked.
	struct UnpackedBlockData
	{
		static __forceinline void unpackNormal(const hkVector4f& packed, hkVector4f& normalOut)
		{
			normalOut = packed;
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BLEND_ENTRIES = 2 };
		hkUint16 m_vertexIndices[8];
		hkUint16 m_boneIndices[16];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e64890
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::TwoBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPN* currentBlendValues, const hclBoneSpaceDeformer::TwoBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::TwoBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkVector4f* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNOperatorCpu_12
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e64e20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNOperatorCpu_16 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (unpacked positions and normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// Writes all four lanes of a vector into a 16-byte aligned vector buffer.
	struct SIMDComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			*(hkVector4f*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index) = v;
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are already unpacked.
	struct UnpackedBlockData
	{
		static __forceinline void unpackNormal(const hkVector4f& packed, hkVector4f& normalOut)
		{
			normalOut = packed;
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BLEND_ENTRIES = 4 };
		hkUint16 m_vertexIndices[4];
		hkUint16 m_boneIndices[16];
		hkUint8 m_padding[8];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e64e20
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::FourBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPN* currentBlendValues, const hclBoneSpaceDeformer::FourBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::SIMDComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::FourBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkVector4f* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNOperatorCpu_16
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e64f90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNOperatorCpu_17 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (unpacked positions and normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// Writes all four lanes of a vector into a 16-byte aligned vector buffer.
	struct SIMDComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			*(hkVector4f*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index) = v;
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are already unpacked.
	struct UnpackedBlockData
	{
		static __forceinline void unpackNormal(const hkVector4f& packed, hkVector4f& normalOut)
		{
			normalOut = packed;
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BLEND_ENTRIES = 3 };
		hkUint16 m_vertexIndices[5];
		hkUint16 m_boneIndices[15];
		hkUint8 m_padding[8];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e64f90
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPN* currentBlendValues, const hclBoneSpaceDeformer::ThreeBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::SIMDComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::ThreeBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkVector4f* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNOperatorCpu_17
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e65100
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNOperatorCpu_18 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (unpacked positions and normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// Writes all four lanes of a vector into a 16-byte aligned vector buffer.
	struct SIMDComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			*(hkVector4f*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index) = v;
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are already unpacked.
	struct UnpackedBlockData
	{
		static __forceinline void unpackNormal(const hkVector4f& packed, hkVector4f& normalOut)
		{
			normalOut = packed;
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BLEND_ENTRIES = 2 };
		hkUint16 m_vertexIndices[8];
		hkUint16 m_boneIndices[16];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e65100
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::TwoBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPN* currentBlendValues, const hclBoneSpaceDeformer::TwoBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::SIMDComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::TwoBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkVector4f* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNOperatorCpu_18
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
