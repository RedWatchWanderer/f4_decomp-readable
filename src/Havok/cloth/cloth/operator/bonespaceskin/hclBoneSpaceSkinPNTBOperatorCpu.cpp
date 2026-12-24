// Functions of Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinPNTBOperatorCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e74890
namespace ns_hclBoneSpaceSkinPNTBOperator_ctor_hclBoneSpaceSkinPNTBOperatorCpu {
extern "C" {
    extern void* hclBoneSpaceSkinPNTBOperator_vftable[];
    void __fastcall hclBoneSpaceSkinOperator_ctor(void* p, uint32_t id);
    void __fastcall hkStringPtr_operator_assign_char(void* dst, const char* s);
}

struct Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x80];
    Base(uint32_t id) { hclBoneSpaceSkinOperator_ctor(this, id); }
};

struct Mid : public Base {
    Mid(uint32_t id) : Base(id) {
        vtbl = hclBoneSpaceSkinPNTBOperator_vftable;
    }
};

struct LocalOp : public Mid {
    Arr a1;
    Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    LocalOp();
};

LocalOp::LocalOp() : Mid(0x15) {
    hkStringPtr_operator_assign_char(nameSlot, "Bone-Space Skin Operator (PNTB)");
}
}   // namespace ns_hclBoneSpaceSkinPNTBOperator_ctor_hclBoneSpaceSkinPNTBOperatorCpu

// @f4 0x141e74900
namespace ns_hclBoneSpaceSkinPNTBOperator_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern void* hclBoneSpaceSkinPNTBOperator_vftable[];
struct Owner {void* vtable;unsigned long long unk008; unsigned long long unk010; unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088;  ArrayStorage first,second;void hclBoneSpaceSkinOperator_dtor();void hclBoneSpaceSkinPNTBOperator_dtor();};
void Owner::hclBoneSpaceSkinPNTBOperator_dtor(){vtable=hclBoneSpaceSkinPNTBOperator_vftable;second.release(1024);first.release(640);hclBoneSpaceSkinOperator_dtor();}
}   // namespace ns_hclBoneSpaceSkinPNTBOperator_dtor

// @f4 0x141e749c0
namespace ns_hclBoneSpaceSkinPNTBOperator_spuElfsSupported {
class hclBoneSpaceSkinPNTBOperator;

unsigned int hclBoneSpaceSkinPNTBOperator_spuElfsSupported(const hclBoneSpaceSkinPNTBOperator*)
{
    return 0x1u;
}
}   // namespace ns_hclBoneSpaceSkinPNTBOperator_spuElfsSupported

// @f4 0x141e749d0
namespace ns_hclBoneSpaceSkinPNTBOperator_spuSupported {
unsigned char* hclBoneSpaceSkinPNTBOperator_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace ns_hclBoneSpaceSkinPNTBOperator_spuSupported

// @f4 0x141e749e0
namespace ns_hclBoneSpaceSkinPNTBOperator_getBufferUsage {
struct Object;

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	char pad34[0x4];
	Member38_Object k38;
};

void hclBoneSpaceDeformer_flagVerticesWritten(void*, unsigned __int64, unsigned int, unsigned int);

void hclBoneSpaceSkinPNTBOperator_getBufferUsage(Object* apThis, unsigned __int64 auiArg1)
{
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k38, auiArg1, apThis->u30, 0);
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k38, auiArg1, apThis->u30, 1);
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k38, auiArg1, apThis->u30, 2);
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k38, auiArg1, apThis->u30, 3);
}
}   // namespace ns_hclBoneSpaceSkinPNTBOperator_getBufferUsage

// @f4 0x141e74a60
namespace ns_hclBoneSpaceSkinPNTBOperator_executeCpu {
class hclTransformSet;

class hclBuffer
{
public:
    int getPositionFormat() const { return m_position.m_flags; }
    int getNormalFormat() const { return m_normal.m_flags; }
    int getTangentFormat() const { return m_tangent.m_flags; }
    int getBitangentFormat() const { return m_bitangent.m_flags; }

private:
    struct Component
    {
        signed char m_flags;
        char m_unknown01[0x17];
    };

    char m_unknown00[0x20];
    Component m_position;
    char m_unknown38[0x10];
    Component m_normal;
    Component m_tangent;
    Component m_bitangent;
};

namespace hclNSBoneSpaceDeformer
{
    struct PackedBlockData;
    struct UnpackedBlockData;
    struct FloatComponent;
    struct SIMDComponent;
}

class hclBoneSpaceDeformer
{
public:
    struct LocalBlockPNTB;
    struct LocalBlockUnpackedPNTB;
};

class hclBoneSpaceSkinOperator
{
protected:
    template<class LocalBlock, class BlockData, class Position, class Normal, class Tangent, class Bitangent>
    void _executeCpu(const LocalBlock* blocks, const hclTransformSet& transformSet, const hclBuffer& buffer) const;

    char m_unknown00[0x90];
    hkArray<hclBoneSpaceDeformer::LocalBlockPNTB> m_localBlocks;
    hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB> m_localBlocksUnpacked;
};

class hclBoneSpaceSkinPNTBOperator : public hclBoneSpaceSkinOperator
{
public:
    void executeCpu(const hclTransformSet& transformSet, const hclBuffer& buffer) const;
};

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_command;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    bool memoryAvailable() const { return m_end < m_capacityMinusPadding; }
    TimerCommand* getEnd() const { return m_end; }
    void setEnd(TimerCommand* end) { m_end = end; }

    void addTimerCommand(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* command = getEnd();
            command->m_command = name;
            command->m_time0 = static_cast<hkUint32>(__rdtsc());
            setEnd(command + 1);
        }
    }

private:
    TimerCommand* m_start;
    TimerCommand* m_end;
    TimerCommand* m_capacity;
    TimerCommand* m_capacityMinusPadding;
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;
extern const char str_TtBone_Space_Skin_PNTB[];
extern const char str_Et[];

inline void endSkinTimer(hkMonitorStream& monitor)
{
    monitor.addTimerCommand(str_Et);
}

// src: PC_PDB_2019 0x141e74a60
void hclBoneSpaceSkinPNTBOperator::executeCpu(const hclTransformSet& transformSet, const hclBuffer& buffer) const
{
    using namespace hclNSBoneSpaceDeformer;
    typedef hclBoneSpaceDeformer::LocalBlockPNTB PackedBlock;
    typedef hclBoneSpaceDeformer::LocalBlockUnpackedPNTB UnpackedBlock;

    hkMonitorStream* monitor = hkMonitorStream_m_instance.getData();
    monitor->addTimerCommand(str_TtBone_Space_Skin_PNTB);

    const int positionIsSimd = buffer.getPositionFormat() & 1;
    const int normalIsSimd = buffer.getNormalFormat() & 1;
    const int tangentIsSimd = buffer.getTangentFormat() & 1;
    const int bitangentIsSimd = buffer.getBitangentFormat() & 1;
    // Encode one SIMD flag per nibble, from position through bitangent.
    const int format = (tangentIsSimd ? 0x10 : 0) + (normalIsSimd ? 0x100 : 0) +
                       (positionIsSimd ? 0x1000 : 0) + bitangentIsSimd;

    if (m_localBlocks.getSize() > 0)
    {
        const PackedBlock* blocks = m_localBlocks.begin();
        switch (format)
        {
        case 0x1000:
            _executeCpu<PackedBlock, PackedBlockData, SIMDComponent, FloatComponent, FloatComponent, FloatComponent>(blocks, transformSet, buffer);
            break;
        case 0x1100:
            _executeCpu<PackedBlock, PackedBlockData, SIMDComponent, SIMDComponent, FloatComponent, FloatComponent>(blocks, transformSet, buffer);
            break;
        case 0x1110:
            _executeCpu<PackedBlock, PackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent, FloatComponent>(blocks, transformSet, buffer);
            break;
        case 0x1111:
            _executeCpu<PackedBlock, PackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent, SIMDComponent>(blocks, transformSet, buffer);
            break;
        default:
            _executeCpu<PackedBlock, PackedBlockData, FloatComponent, FloatComponent, FloatComponent, FloatComponent>(blocks, transformSet, buffer);
            break;
        }
    }
    else
    {
        switch (format)
        {
        default:
            _executeCpu<UnpackedBlock, UnpackedBlockData, FloatComponent, FloatComponent, FloatComponent, FloatComponent>(m_localBlocksUnpacked.begin(), transformSet, buffer);
            break;
        case 0x1111:
            _executeCpu<UnpackedBlock, UnpackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent, SIMDComponent>(m_localBlocksUnpacked.begin(), transformSet, buffer);
            break;
        case 0x1110:
            _executeCpu<UnpackedBlock, UnpackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent, FloatComponent>(m_localBlocksUnpacked.begin(), transformSet, buffer);
            break;
        case 0x1100:
            _executeCpu<UnpackedBlock, UnpackedBlockData, SIMDComponent, SIMDComponent, FloatComponent, FloatComponent>(m_localBlocksUnpacked.begin(), transformSet, buffer);
            // Fall through and also run the position-only SIMD specialization.
        case 0x1000:
            _executeCpu<UnpackedBlock, UnpackedBlockData, SIMDComponent, FloatComponent, FloatComponent, FloatComponent>(m_localBlocksUnpacked.begin(), transformSet, buffer);
            break;
        }
    }
    endSkinTimer(*monitor);
}
}   // namespace ns_hclBoneSpaceSkinPNTBOperator_executeCpu

// @f4 0x141e74c90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_FloatComponent_FourBlendEntryBlock {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        const hclVectorBuffer *buffer = m_buffer;
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(buffer->m_bufferStart + buffer->m_stride * vertexIndex));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUint32, const hkVector4f &) const {}
};
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    hkVector4f get() const {
        hkVector4f value;
        m_current->unpack(value);
        return value;
    }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 4, NUM_BLENDS = 4 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e74c90
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockPNTB, hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::FourBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockPNTB *, const hclBoneSpaceDeformer::FourBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_FloatComponent_FourBlendEntryBlock
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e74f70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_FloatComponent_ThreeBlendEntryBlock {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        const hclVectorBuffer *buffer = m_buffer;
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(buffer->m_bufferStart + buffer->m_stride * vertexIndex));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUint32, const hkVector4f &) const {}
};
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    hkVector4f get() const {
        hkVector4f value;
        m_current->unpack(value);
        return value;
    }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 5, NUM_BLENDS = 3 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e74f70
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockPNTB, hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockPNTB *, const hclBoneSpaceDeformer::ThreeBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_FloatComponent_ThreeBlendEntryBlock
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e75250
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_FloatComponent_TwoBlendEntryBlock {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        hkUint8 *base = m_buffer->m_bufferStart;
        value.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<hkFloat32 *>(base + m_buffer->m_stride * vertexIndex));
    }
};
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    hkVector4f get() const {
        hkVector4f value;
        m_current->unpack(value);
        return value;
    }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct TwoBlendEntryBlock {
        enum { NUM_VERTICES = 8, NUM_BLENDS = 2 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e75250
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockPNTB, hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::TwoBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockPNTB *, const hclBoneSpaceDeformer::TwoBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_FloatComponent_TwoBlendEntryBlock
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e75530
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_FourBlendEntryBlock {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUint32, const hkVector4f &) const {}
};
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    hkVector4f get() const {
        hkVector4f value;
        m_current->unpack(value);
        return value;
    }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 4, NUM_BLENDS = 4 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e75530
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockPNTB, hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclBoneSpaceDeformer::FourBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockPNTB *, const hclBoneSpaceDeformer::FourBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_FourBlendEntryBlock
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e757e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_ThreeBlendEntryBlock {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUint32, const hkVector4f &) const {}
};
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    hkVector4f get() const {
        hkVector4f value;
        m_current->unpack(value);
        return value;
    }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 5, NUM_BLENDS = 3 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e757e0
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockPNTB, hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockPNTB *, const hclBoneSpaceDeformer::ThreeBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_ThreeBlendEntryBlock
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e75a90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_TwoBlendEntryBlock {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUint32, const hkVector4f &) const {}
};
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    hkVector4f get() const {
        hkVector4f value;
        m_current->unpack(value);
        return value;
    }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct TwoBlendEntryBlock {
        enum { NUM_VERTICES = 8, NUM_BLENDS = 2 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e75a90
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockPNTB, hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclBoneSpaceDeformer::TwoBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockPNTB *, const hclBoneSpaceDeformer::TwoBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_TwoBlendEntryBlock
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e75d40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpe {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUint32, const hkVector4f &) const {}
};
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    hkVector4f get() const {
        hkVector4f value;
        m_current->unpack(value);
        return value;
    }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 4, NUM_BLENDS = 4 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e75d40
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockPNTB, hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::FourBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockPNTB *, const hclBoneSpaceDeformer::FourBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpe
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e76000
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpe_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUint32, const hkVector4f &) const {}
};
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    hkVector4f get() const {
        hkVector4f value;
        m_current->unpack(value);
        return value;
    }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 5, NUM_BLENDS = 3 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e76000
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockPNTB, hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockPNTB *, const hclBoneSpaceDeformer::ThreeBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpe_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e762c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpe_3 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUint32, const hkVector4f &) const {}
};
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    hkVector4f get() const {
        hkVector4f value;
        m_current->unpack(value);
        return value;
    }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct TwoBlendEntryBlock {
        enum { NUM_VERTICES = 8, NUM_BLENDS = 2 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e762c0
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockPNTB, hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::TwoBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockPNTB *, const hclBoneSpaceDeformer::TwoBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpe_3
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e76580
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpe_4 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        hkUint8 *base = m_buffer->m_bufferStart;
        value.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<hkFloat32 *>(base + m_buffer->m_stride * vertexIndex));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUint32, const hkVector4f &) const {}
};
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    hkVector4f get() const {
        hkVector4f value;
        m_current->unpack(value);
        return value;
    }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 4, NUM_BLENDS = 4 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e76580
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockPNTB, hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::FourBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockPNTB *, const hclBoneSpaceDeformer::FourBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpe_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e76840
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpe_5 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        const hclVectorBuffer *buffer = m_buffer;
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(buffer->m_bufferStart + buffer->m_stride * vertexIndex));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUint32, const hkVector4f &) const {}
};
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    hkVector4f get() const {
        hkVector4f value;
        m_current->unpack(value);
        return value;
    }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 5, NUM_BLENDS = 3 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e76840
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockPNTB, hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockPNTB *, const hclBoneSpaceDeformer::ThreeBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpe_5
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e76b00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpe_6 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        const hclVectorBuffer *buffer = m_buffer;
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(buffer->m_bufferStart + buffer->m_stride * vertexIndex));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUint32, const hkVector4f &) const {}
};
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    hkVector4f get() const {
        hkVector4f value;
        m_current->unpack(value);
        return value;
    }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct TwoBlendEntryBlock {
        enum { NUM_VERTICES = 8, NUM_BLENDS = 2 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e76b00
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockPNTB, hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::TwoBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockPNTB *, const hclBoneSpaceDeformer::TwoBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpe_6
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e76dc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpe_7 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        hkUint8 *base = m_buffer->m_bufferStart;
        value.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<hkFloat32 *>(base + m_buffer->m_stride * vertexIndex));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUint32, const hkVector4f &) const {}
};
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    hkVector4f get() const {
        hkVector4f value;
        m_current->unpack(value);
        return value;
    }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 4, NUM_BLENDS = 4 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e76dc0
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockPNTB, hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::FourBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockPNTB *, const hclBoneSpaceDeformer::FourBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::FloatComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpe_7
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e77090
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpe_8 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        hkUint8 *base = m_buffer->m_bufferStart;
        value.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<hkFloat32 *>(base + m_buffer->m_stride * vertexIndex));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUint32, const hkVector4f &) const {}
};
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    hkVector4f get() const {
        hkVector4f value;
        m_current->unpack(value);
        return value;
    }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 5, NUM_BLENDS = 3 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e77090
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockPNTB, hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockPNTB *, const hclBoneSpaceDeformer::ThreeBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::FloatComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpe_8
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e77360
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpe_9 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        hkUint8 *base = m_buffer->m_bufferStart;
        value.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<hkFloat32 *>(base + m_buffer->m_stride * vertexIndex));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUint32, const hkVector4f &) const {}
};
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    hkVector4f get() const {
        hkVector4f value;
        m_current->unpack(value);
        return value;
    }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct TwoBlendEntryBlock {
        enum { NUM_VERTICES = 8, NUM_BLENDS = 2 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e77360
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockPNTB, hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::TwoBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockPNTB *, const hclBoneSpaceDeformer::TwoBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::FloatComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpe_9
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e77630
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent_FourBlendEntryBlock {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex));
    }
};
struct UnpackedBlockData {
    const hkVector4f *m_current;
    hkVector4f get() const { return *m_current; }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 4, NUM_BLENDS = 4 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e77630
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::FourBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::FourBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent_FourBlendEntryBlock
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e778b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent_ThreeBlendEntryBlock {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex));
    }
};
struct UnpackedBlockData {
    const hkVector4f *m_current;
    hkVector4f get() const { return *m_current; }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 5, NUM_BLENDS = 3 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e778b0
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::ThreeBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent_ThreeBlendEntryBlock
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e77b30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent_TwoBlendEntryBlock {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex));
    }
};
struct UnpackedBlockData {
    const hkVector4f *m_current;
    hkVector4f get() const { return *m_current; }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct TwoBlendEntryBlock {
        enum { NUM_VERTICES = 8, NUM_BLENDS = 2 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e77b30
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::TwoBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::TwoBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent_TwoBlendEntryBlock
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e77db0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_SIMDComponent_FourBlendEntryBlock {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct UnpackedBlockData {
    const hkVector4f *m_current;
    hkVector4f get() const { return *m_current; }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 4, NUM_BLENDS = 4 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e77db0
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclBoneSpaceDeformer::FourBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::FourBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_SIMDComponent_FourBlendEntryBlock
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e78020
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_SIMDComponent_ThreeBlendEntryBlock {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct UnpackedBlockData {
    const hkVector4f *m_current;
    hkVector4f get() const { return *m_current; }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 5, NUM_BLENDS = 3 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e78020
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::ThreeBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_SIMDComponent_ThreeBlendEntryBlock
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e78290
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_SIMDComponent_TwoBlendEntryBlock {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct UnpackedBlockData {
    const hkVector4f *m_current;
    hkVector4f get() const { return *m_current; }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct TwoBlendEntryBlock {
        enum { NUM_VERTICES = 8, NUM_BLENDS = 2 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e78290
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclBoneSpaceDeformer::TwoBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::TwoBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_SIMDComponent_TwoBlendEntryBlock
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e78500
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNTBOperatorCpu {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex));
    }
};
struct UnpackedBlockData {
    const hkVector4f *m_current;
    hkVector4f get() const { return *m_current; }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 4, NUM_BLENDS = 4 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e78500
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::FourBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::FourBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNTBOperatorCpu
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e78770
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNTBOperatorCpu_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex));
    }
};
struct UnpackedBlockData {
    const hkVector4f *m_current;
    hkVector4f get() const { return *m_current; }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 5, NUM_BLENDS = 3 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e78770
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::ThreeBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNTBOperatorCpu_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e789e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNTBOperatorCpu_3 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex));
    }
};
struct UnpackedBlockData {
    const hkVector4f *m_current;
    hkVector4f get() const { return *m_current; }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct TwoBlendEntryBlock {
        enum { NUM_VERTICES = 8, NUM_BLENDS = 2 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e789e0
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::TwoBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::TwoBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNTBOperatorCpu_3
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e78c50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNTBOperatorCpu_4 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex));
    }
};
struct UnpackedBlockData {
    const hkVector4f *m_current;
    hkVector4f get() const { return *m_current; }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 4, NUM_BLENDS = 4 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e78c50
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::FourBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::FourBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNTBOperatorCpu_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e78ed0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNTBOperatorCpu_5 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex));
    }
};
struct UnpackedBlockData {
    const hkVector4f *m_current;
    hkVector4f get() const { return *m_current; }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 5, NUM_BLENDS = 3 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e78ed0
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::ThreeBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNTBOperatorCpu_5
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e79150
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNTBOperatorCpu_6 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex));
    }
};
struct UnpackedBlockData {
    const hkVector4f *m_current;
    hkVector4f get() const { return *m_current; }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct TwoBlendEntryBlock {
        enum { NUM_VERTICES = 8, NUM_BLENDS = 2 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e79150
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::TwoBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::TwoBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNTBOperatorCpu_6
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e793d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNTBOperatorCpu_7 {
// src: PC_PDB_2019 0x141e793d0
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* unpacked) : m_currentUnpacked(unpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			blendData.m_component = *m_currentUnpacked;
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = v;
		}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			vertexData.m_blendValue.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			blendData.m_component.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			v.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BONES = 4 };
		unsigned short m_vertexIndices[4];
		unsigned short m_boneIndices[16];
		unsigned char m_padding[8];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const ENTRY_BLOCK* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess);
};

template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(
	const LOCAL_BLOCK* currentBlendValues,
	const ENTRY_BLOCK* currentBlendBlock,
	const hkMatrix4f* compositeMatrices,
	const POS_COMP& positionAccess,
	const NORM_COMP& normalAccess,
	const TANG_COMP& tangentAccess,
	const BITANG_COMP& biTangentAccess)
{
	hkMath::prefetch128(currentBlendBlock);
	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
	BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
	BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	for (int i = 0; i < ENTRY_BLOCK::NUM_VERTICES; ++i)
	{
		const unsigned int vertexIndex = currentBlendBlock->m_vertexIndices[i];
		hkVector4f position;
		position.setZero();
		typename NORM_COMP::VertexData normal;
		normal.initBlend();
		typename TANG_COMP::VertexData tangent;
		tangent.initBlend();
		typename BITANG_COMP::VertexData biTangent;
		biTangent.initBlend();
		for (int j = 0; j < ENTRY_BLOCK::NUM_BONES; ++j)
		{
			const hkMatrix4f& m = compositeMatrices[*boneIndices];
			typename NORM_COMP::BlendData normalBlend;
			normalBlock.unpack(normalBlend);
			typename TANG_COMP::BlendData tangentBlend;
			tangentBlock.unpack(tangentBlend);
			typename BITANG_COMP::BlendData biTangentBlend;
			biTangentBlock.unpack(biTangentBlend);
			hkVector4f posTransformed;
			m.multiplyVector(*localPosition, posTransformed);
			normalBlend.transform(m);
			tangentBlend.transform(m);
			biTangentBlend.transform(m);
			position.add(posTransformed);
			normal.blend(normalBlend);
			tangent.blend(tangentBlend);
			biTangent.blend(biTangentBlend);
			++localPosition;
			normalBlock.next();
			tangentBlock.next();
			biTangentBlock.next();
			++boneIndices;
		}
		positionAccess.store(vertexIndex, position);
		normalAccess.store(vertexIndex, normal);
		tangentAccess.store(vertexIndex, tangent);
		biTangentAccess.store(vertexIndex, biTangent);
	}
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
	hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclBoneSpaceDeformer::FourBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclBoneSpaceDeformer::FourBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNTBOperatorCpu_7
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e79640
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNTBOperatorCpu_8 {
// src: PC_PDB_2019 0x141e79640
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* unpacked) : m_currentUnpacked(unpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			blendData.m_component = *m_currentUnpacked;
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = v;
		}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			vertexData.m_blendValue.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			blendData.m_component.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			v.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BONES = 3 };
		unsigned short m_vertexIndices[5];
		unsigned short m_boneIndices[15];
		unsigned char m_padding[8];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const ENTRY_BLOCK* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess);
};

template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(
	const LOCAL_BLOCK* currentBlendValues,
	const ENTRY_BLOCK* currentBlendBlock,
	const hkMatrix4f* compositeMatrices,
	const POS_COMP& positionAccess,
	const NORM_COMP& normalAccess,
	const TANG_COMP& tangentAccess,
	const BITANG_COMP& biTangentAccess)
{
	hkMath::prefetch128(currentBlendBlock);
	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
	BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
	BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	for (int i = 0; i < ENTRY_BLOCK::NUM_VERTICES; ++i)
	{
		const unsigned int vertexIndex = currentBlendBlock->m_vertexIndices[i];
		hkVector4f position;
		position.setZero();
		typename NORM_COMP::VertexData normal;
		normal.initBlend();
		typename TANG_COMP::VertexData tangent;
		tangent.initBlend();
		typename BITANG_COMP::VertexData biTangent;
		biTangent.initBlend();
		for (int j = 0; j < ENTRY_BLOCK::NUM_BONES; ++j)
		{
			const hkMatrix4f& m = compositeMatrices[*boneIndices];
			typename NORM_COMP::BlendData normalBlend;
			normalBlock.unpack(normalBlend);
			typename TANG_COMP::BlendData tangentBlend;
			tangentBlock.unpack(tangentBlend);
			typename BITANG_COMP::BlendData biTangentBlend;
			biTangentBlock.unpack(biTangentBlend);
			hkVector4f posTransformed;
			m.multiplyVector(*localPosition, posTransformed);
			normalBlend.transform(m);
			tangentBlend.transform(m);
			biTangentBlend.transform(m);
			position.add(posTransformed);
			normal.blend(normalBlend);
			tangent.blend(tangentBlend);
			biTangent.blend(biTangentBlend);
			++localPosition;
			normalBlock.next();
			tangentBlock.next();
			biTangentBlock.next();
			++boneIndices;
		}
		positionAccess.store(vertexIndex, position);
		normalAccess.store(vertexIndex, normal);
		tangentAccess.store(vertexIndex, tangent);
		biTangentAccess.store(vertexIndex, biTangent);
	}
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
	hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclBoneSpaceDeformer::ThreeBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNTBOperatorCpu_8
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e798b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNTBOperatorCpu_9 {
// src: PC_PDB_2019 0x141e798b0
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* unpacked) : m_currentUnpacked(unpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			blendData.m_component = *m_currentUnpacked;
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = v;
		}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			vertexData.m_blendValue.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			blendData.m_component.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			v.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BONES = 2 };
		unsigned short m_vertexIndices[8];
		unsigned short m_boneIndices[16];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const ENTRY_BLOCK* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess);
};

template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(
	const LOCAL_BLOCK* currentBlendValues,
	const ENTRY_BLOCK* currentBlendBlock,
	const hkMatrix4f* compositeMatrices,
	const POS_COMP& positionAccess,
	const NORM_COMP& normalAccess,
	const TANG_COMP& tangentAccess,
	const BITANG_COMP& biTangentAccess)
{
	hkMath::prefetch128(currentBlendBlock);
	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
	BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
	BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	for (int i = 0; i < ENTRY_BLOCK::NUM_VERTICES; ++i)
	{
		const unsigned int vertexIndex = currentBlendBlock->m_vertexIndices[i];
		hkVector4f position;
		position.setZero();
		typename NORM_COMP::VertexData normal;
		normal.initBlend();
		typename TANG_COMP::VertexData tangent;
		tangent.initBlend();
		typename BITANG_COMP::VertexData biTangent;
		biTangent.initBlend();
		for (int j = 0; j < ENTRY_BLOCK::NUM_BONES; ++j)
		{
			const hkMatrix4f& m = compositeMatrices[*boneIndices];
			typename NORM_COMP::BlendData normalBlend;
			normalBlock.unpack(normalBlend);
			typename TANG_COMP::BlendData tangentBlend;
			tangentBlock.unpack(tangentBlend);
			typename BITANG_COMP::BlendData biTangentBlend;
			biTangentBlock.unpack(biTangentBlend);
			hkVector4f posTransformed;
			m.multiplyVector(*localPosition, posTransformed);
			normalBlend.transform(m);
			tangentBlend.transform(m);
			biTangentBlend.transform(m);
			position.add(posTransformed);
			normal.blend(normalBlend);
			tangent.blend(tangentBlend);
			biTangent.blend(biTangentBlend);
			++localPosition;
			normalBlock.next();
			tangentBlock.next();
			biTangentBlock.next();
			++boneIndices;
		}
		positionAccess.store(vertexIndex, position);
		normalAccess.store(vertexIndex, normal);
		tangentAccess.store(vertexIndex, tangent);
		biTangentAccess.store(vertexIndex, biTangent);
	}
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
	hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclBoneSpaceDeformer::TwoBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclBoneSpaceDeformer::TwoBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformBlock_hclBoneSpaceSkinPNTBOperatorCpu_9
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e79b20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_FloatComponent {
// src: PC_PDB_2019 0x141e79b20
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
	__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
	extern unsigned long hkMonitorStream_m_instance;
}

class hkMonitorStream
{
public:
	static __forceinline hkMonitorStream* getInstancePtr()
	{
		return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline char* getEnd() { return m_end; }
	__forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
	__forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	__forceinline void setEnd(char* ptr) { m_end = ptr; }

	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;

	typedef hkUint32 TimerValue;

	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		TimerValue m_time0;
		TimerValue m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<hkUint32>(__rdtsc());
		}
	};
};

class hkTimeFunctionHelper
{
public:
	__forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
	__forceinline ~hkTimeFunctionHelper()
	{
		if (m_streamPtr->memoryAvailable())
		{
			hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
			h->m_commandAndMonitor = "Et";
			h->setTime();
			m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
	hkMonitorStream* m_streamPtr;
};

static __forceinline void hkTimerBeginBoneSpace(hkMonitorStream& stream)
{
	if (stream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
		h->m_commandAndMonitor = "TtBone Space Deformer";
		h->setTime();
		stream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

struct hclTriangleBuffer
{
	const void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject
{
public:
	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	unsigned int m_currentShadowIndex;
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, unsigned short, unsigned short) {}
		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
		__forceinline void nextBatch() {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* packed) : m_currentPacked(packed) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			m_currentPacked->unpack(blendData.m_component);
		}
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* unpacked) : m_currentUnpacked(unpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			blendData.m_component = *m_currentUnpacked;
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = v;
		}

		__forceinline void nextBatch() {}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			vertexData.m_blendValue.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			blendData.m_component.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			v.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void nextBatch() {}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BONES = 2 };
		unsigned short m_vertexIndices[8];
		unsigned short m_boneIndices[16];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BONES = 3 };
		unsigned short m_vertexIndices[5];
		unsigned short m_boneIndices[15];
		unsigned char m_padding[8];
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BONES = 4 };
		unsigned short m_vertexIndices[4];
		unsigned short m_boneIndices[16];
		unsigned char m_padding[8];
	};

	struct LocalBlockPNTB
	{
		hkVector4f m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
	};

	static __forceinline const hkPackedVector3* getLocalNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkPackedVector3* getLocalTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkPackedVector3* getLocalBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<unsigned char, hkContainerHeapAllocator> m_controlBytes;
	unsigned short m_startVertexIndex;
	unsigned short m_endVertexIndex;
	unsigned short m_batchSizeSpu;
	hkBool m_partialWrite;

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
	static __forceinline void _boneSpaceDeformBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const ENTRY_BLOCK* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(currentBlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
		for (int i = 0; i < ENTRY_BLOCK::NUM_VERTICES; ++i)
		{
			const unsigned int vertexIndex = currentBlendBlock->m_vertexIndices[i];
			hkVector4f position;
			position.setZero();
			typename NORM_COMP::VertexData normal;
			normal.initBlend();
			typename TANG_COMP::VertexData tangent;
			tangent.initBlend();
			typename BITANG_COMP::VertexData biTangent;
			biTangent.initBlend();
			for (int j = 0; j < ENTRY_BLOCK::NUM_BONES; ++j)
			{
				const hkMatrix4f& m = compositeMatrices[*boneIndices];
				typename NORM_COMP::BlendData normalBlend;
				normalBlock.unpack(normalBlend);
				typename TANG_COMP::BlendData tangentBlend;
				tangentBlock.unpack(tangentBlend);
				typename BITANG_COMP::BlendData biTangentBlend;
				biTangentBlock.unpack(biTangentBlend);
				hkVector4f posTransformed;
				m.multiplyVector(*localPosition, posTransformed);
				normalBlend.transform(m);
				tangentBlend.transform(m);
				biTangentBlend.transform(m);
				position.add(posTransformed);
				normal.blend(normalBlend);
				tangent.blend(tangentBlend);
				biTangent.blend(biTangentBlend);
				++localPosition;
				normalBlock.next();
				tangentBlock.next();
				biTangentBlock.next();
				++boneIndices;
			}
			positionAccess.store(vertexIndex, position);
			normalAccess.store(vertexIndex, normal);
			tangentAccess.store(vertexIndex, tangent);
			biTangentAccess.store(vertexIndex, biTangent);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static __forceinline void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(current1BlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
		for (int i = 0; i < 16; ++i)
		{
			const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
			const hkMatrix4f& m = compositeMatrices[*boneIndices];
			typename NORM_COMP::BlendData normalBlend;
			normalBlock.unpack(normalBlend);
			typename TANG_COMP::BlendData tangentBlend;
			tangentBlock.unpack(tangentBlend);
			typename BITANG_COMP::BlendData biTangentBlend;
			biTangentBlock.unpack(biTangentBlend);
			hkVector4f posTransformed;
			m.multiplyVector(*localPosition, posTransformed);
			normalBlend.transform(m);
			tangentBlend.transform(m);
			biTangentBlend.transform(m);
			++localPosition;
			normalBlock.next();
			tangentBlock.next();
			biTangentBlock.next();
			++boneIndices;
			positionAccess.store(vertexIndex, posTransformed);
			normalAccess.store(vertexIndex, normalBlend);
			tangentAccess.store(vertexIndex, tangentBlend);
			biTangentAccess.store(vertexIndex, biTangentBlend);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	void _boneSpaceDeformCpu(
		const LOCAL_BLOCK* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;
};

template <>
void hclBoneSpaceDeformer::_boneSpaceDeformCpu<
	hclBoneSpaceDeformer::LocalBlockPNTB,
	hclNSBoneSpaceDeformer::PackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent>(
	const hclBoneSpaceDeformer::LocalBlockPNTB* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	typedef hclBoneSpaceDeformer::LocalBlockPNTB LOCAL_BLOCK;
	typedef hclNSBoneSpaceDeformer::PackedBlockData BLOCK_DATA;
	typedef hclNSBoneSpaceDeformer::FloatComponent POS_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent NORM_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent TANG_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent BITANG_COMP;
	hkMonitorStream* _timerStreamPtr = hkMonitorStream::getInstancePtr();
	hkTimerBeginBoneSpace(*_timerStreamPtr);
	hkTimeFunctionHelper _timerHelper(_timerStreamPtr);

	const hkUint8* controlByte = m_controlBytes.begin();
	const FourBlendEntryBlock* current4BlendBlock = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* current3BlendBlock = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* current2BlendBlock = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* current1BlendBlock = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	POS_COMP positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NORM_COMP normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TANG_COMP tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BITANG_COMP biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);
		switch (*controlByte)
		{
		case 0:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current4BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current4BlendBlock);
			break;
		case 1:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current3BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current3BlendBlock);
			break;
		case 2:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current2BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current2BlendBlock);
			break;
		case 3:
			_boneSpaceDeformOneBlendBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current1BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current1BlendBlock);
			break;
		case 4:
			positionAccess.nextBatch();
			normalAccess.nextBatch();
			tangentAccess.nextBatch();
			biTangentAccess.nextBatch();
			break;
		default:
			break;
		}
		++controlByte;
	}
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_FloatComponent
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e7a710
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera {
// src: PC_PDB_2019 0x141e7a710
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
	__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
	extern unsigned long hkMonitorStream_m_instance;
}

class hkMonitorStream
{
public:
	static __forceinline hkMonitorStream* getInstancePtr()
	{
		return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline char* getEnd() { return m_end; }
	__forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
	__forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	__forceinline void setEnd(char* ptr) { m_end = ptr; }

	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;

	typedef hkUint32 TimerValue;

	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		TimerValue m_time0;
		TimerValue m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<hkUint32>(__rdtsc());
		}
	};
};

class hkTimeFunctionHelper
{
public:
	__forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
	__forceinline ~hkTimeFunctionHelper()
	{
		if (m_streamPtr->memoryAvailable())
		{
			hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
			h->m_commandAndMonitor = "Et";
			h->setTime();
			m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
	hkMonitorStream* m_streamPtr;
};

static __forceinline void hkTimerBeginBoneSpace(hkMonitorStream& stream)
{
	if (stream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
		h->m_commandAndMonitor = "TtBone Space Deformer";
		h->setTime();
		stream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

struct hclTriangleBuffer
{
	const void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject
{
public:
	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	unsigned int m_currentShadowIndex;
};

struct hclBufferUtils
{
	static __forceinline hkVector4f& accessVectorSIMD(const hclVectorBuffer& buffer, unsigned int index)
	{
		return *hkAddByteOffset(static_cast<hkVector4f*>(buffer.m_bufferStart), index * buffer.m_stride);
	}
	static __forceinline void setVector(const hclVectorBuffer& buffer, unsigned int index, const hkVector4f& v)
	{
		hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(buffer.m_bufferStart), index * buffer.m_stride);
		v.store<3, HK_IO_NATIVE_ALIGNED>(ptr);
	}
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, unsigned short, unsigned short) {}
		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
		__forceinline void nextBatch() {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* packed) : m_currentPacked(packed) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			m_currentPacked->unpack(blendData.m_component);
		}
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* unpacked) : m_currentUnpacked(unpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			blendData.m_component = *m_currentUnpacked;
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			hclBufferUtils::accessVectorSIMD(m_vectorBuffer, vertexIndex) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			hclBufferUtils::accessVectorSIMD(m_vectorBuffer, vertexIndex) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			hclBufferUtils::accessVectorSIMD(m_vectorBuffer, vertexIndex) = v;
		}

		__forceinline void nextBatch() {}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			hclBufferUtils::setVector(m_vectorBuffer, vertexIndex, vertexData.m_blendValue);
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			hclBufferUtils::setVector(m_vectorBuffer, vertexIndex, blendData.m_component);
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			hclBufferUtils::setVector(m_vectorBuffer, vertexIndex, v);
		}

		__forceinline void nextBatch() {}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BONES = 2 };
		unsigned short m_vertexIndices[8];
		unsigned short m_boneIndices[16];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BONES = 3 };
		unsigned short m_vertexIndices[5];
		unsigned short m_boneIndices[15];
		unsigned char m_padding[8];
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BONES = 4 };
		unsigned short m_vertexIndices[4];
		unsigned short m_boneIndices[16];
		unsigned char m_padding[8];
	};

	struct LocalBlockPNTB
	{
		hkVector4f m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
	};

	static __forceinline const hkPackedVector3* getLocalNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkPackedVector3* getLocalTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkPackedVector3* getLocalBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<unsigned char, hkContainerHeapAllocator> m_controlBytes;
	unsigned short m_startVertexIndex;
	unsigned short m_endVertexIndex;
	unsigned short m_batchSizeSpu;
	hkBool m_partialWrite;

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
	static __forceinline void _boneSpaceDeformBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const ENTRY_BLOCK* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(currentBlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
		for (int i = 0; i < ENTRY_BLOCK::NUM_VERTICES; ++i)
		{
			const unsigned int vertexIndex = currentBlendBlock->m_vertexIndices[i];
			hkVector4f position;
			position.setZero();
			typename NORM_COMP::VertexData normal;
			normal.initBlend();
			typename TANG_COMP::VertexData tangent;
			tangent.initBlend();
			typename BITANG_COMP::VertexData biTangent;
			biTangent.initBlend();
			for (int j = 0; j < ENTRY_BLOCK::NUM_BONES; ++j)
			{
				const hkMatrix4f& m = compositeMatrices[*boneIndices];
				typename NORM_COMP::BlendData normalBlend;
				normalBlock.unpack(normalBlend);
				typename TANG_COMP::BlendData tangentBlend;
				tangentBlock.unpack(tangentBlend);
				typename BITANG_COMP::BlendData biTangentBlend;
				biTangentBlock.unpack(biTangentBlend);
				hkVector4f posTransformed;
				m.multiplyVector(*localPosition, posTransformed);
				normalBlend.transform(m);
				tangentBlend.transform(m);
				biTangentBlend.transform(m);
				position.add(posTransformed);
				normal.blend(normalBlend);
				tangent.blend(tangentBlend);
				biTangent.blend(biTangentBlend);
				++localPosition;
				normalBlock.next();
				tangentBlock.next();
				biTangentBlock.next();
				++boneIndices;
			}
			positionAccess.store(vertexIndex, position);
			normalAccess.store(vertexIndex, normal);
			tangentAccess.store(vertexIndex, tangent);
			biTangentAccess.store(vertexIndex, biTangent);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static __forceinline void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(current1BlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
		for (int i = 0; i < 16; ++i)
		{
			const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
			const hkMatrix4f& m = compositeMatrices[*boneIndices];
			typename NORM_COMP::BlendData normalBlend;
			normalBlock.unpack(normalBlend);
			typename TANG_COMP::BlendData tangentBlend;
			tangentBlock.unpack(tangentBlend);
			typename BITANG_COMP::BlendData biTangentBlend;
			biTangentBlock.unpack(biTangentBlend);
			hkVector4f posTransformed;
			m.multiplyVector(*localPosition, posTransformed);
			normalBlend.transform(m);
			tangentBlend.transform(m);
			biTangentBlend.transform(m);
			++localPosition;
			normalBlock.next();
			tangentBlock.next();
			biTangentBlock.next();
			++boneIndices;
			positionAccess.store(vertexIndex, posTransformed);
			normalAccess.store(vertexIndex, normalBlend);
			tangentAccess.store(vertexIndex, tangentBlend);
			biTangentAccess.store(vertexIndex, biTangentBlend);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	void _boneSpaceDeformCpu(
		const LOCAL_BLOCK* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;
};

template <>
void hclBoneSpaceDeformer::_boneSpaceDeformCpu<
	hclBoneSpaceDeformer::LocalBlockPNTB,
	hclNSBoneSpaceDeformer::PackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent>(
	const hclBoneSpaceDeformer::LocalBlockPNTB* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	typedef hclBoneSpaceDeformer::LocalBlockPNTB LOCAL_BLOCK;
	typedef hclNSBoneSpaceDeformer::PackedBlockData BLOCK_DATA;
	typedef hclNSBoneSpaceDeformer::SIMDComponent POS_COMP;
	typedef hclNSBoneSpaceDeformer::SIMDComponent NORM_COMP;
	typedef hclNSBoneSpaceDeformer::SIMDComponent TANG_COMP;
	typedef hclNSBoneSpaceDeformer::SIMDComponent BITANG_COMP;
	hkMonitorStream* _timerStreamPtr = hkMonitorStream::getInstancePtr();
	hkTimerBeginBoneSpace(*_timerStreamPtr);
	hkTimeFunctionHelper _timerHelper(_timerStreamPtr);

	const hkUint8* controlByte = m_controlBytes.begin();
	const FourBlendEntryBlock* current4BlendBlock = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* current3BlendBlock = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* current2BlendBlock = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* current1BlendBlock = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	POS_COMP positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NORM_COMP normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TANG_COMP tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BITANG_COMP biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);
		switch (*controlByte)
		{
		case 0:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current4BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current4BlendBlock);
			break;
		case 1:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current3BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current3BlendBlock);
			break;
		case 2:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current2BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current2BlendBlock);
			break;
		case 3:
			_boneSpaceDeformOneBlendBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current1BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current1BlendBlock);
			break;
		case 4:
			positionAccess.nextBatch();
			normalAccess.nextBatch();
			tangentAccess.nextBatch();
			biTangentAccess.nextBatch();
			break;
		default:
			break;
		}
		++controlByte;
	}
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e7b250
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_2 {
// src: PC_PDB_2019 0x141e7b250
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
	__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
	extern unsigned long hkMonitorStream_m_instance;
}

class hkMonitorStream
{
public:
	static __forceinline hkMonitorStream* getInstancePtr()
	{
		return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline char* getEnd() { return m_end; }
	__forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
	__forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	__forceinline void setEnd(char* ptr) { m_end = ptr; }

	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;

	typedef hkUint32 TimerValue;

	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		TimerValue m_time0;
		TimerValue m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<hkUint32>(__rdtsc());
		}
	};
};

class hkTimeFunctionHelper
{
public:
	__forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
	__forceinline ~hkTimeFunctionHelper()
	{
		if (m_streamPtr->memoryAvailable())
		{
			hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
			h->m_commandAndMonitor = "Et";
			h->setTime();
			m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
	hkMonitorStream* m_streamPtr;
};

static __forceinline void hkTimerBeginBoneSpace(hkMonitorStream& stream)
{
	if (stream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
		h->m_commandAndMonitor = "TtBone Space Deformer";
		h->setTime();
		stream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

struct hclTriangleBuffer
{
	const void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject
{
public:
	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	unsigned int m_currentShadowIndex;
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, unsigned short, unsigned short) {}
		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
		__forceinline void nextBatch() {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* packed) : m_currentPacked(packed) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			m_currentPacked->unpack(blendData.m_component);
		}
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* unpacked) : m_currentUnpacked(unpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			blendData.m_component = *m_currentUnpacked;
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = v;
		}

		__forceinline void nextBatch() {}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			vertexData.m_blendValue.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			blendData.m_component.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			v.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void nextBatch() {}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BONES = 2 };
		unsigned short m_vertexIndices[8];
		unsigned short m_boneIndices[16];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BONES = 3 };
		unsigned short m_vertexIndices[5];
		unsigned short m_boneIndices[15];
		unsigned char m_padding[8];
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BONES = 4 };
		unsigned short m_vertexIndices[4];
		unsigned short m_boneIndices[16];
		unsigned char m_padding[8];
	};

	struct LocalBlockPNTB
	{
		hkVector4f m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
	};

	static __forceinline const hkPackedVector3* getLocalNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkPackedVector3* getLocalTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkPackedVector3* getLocalBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<unsigned char, hkContainerHeapAllocator> m_controlBytes;
	unsigned short m_startVertexIndex;
	unsigned short m_endVertexIndex;
	unsigned short m_batchSizeSpu;
	hkBool m_partialWrite;

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
	static __forceinline void _boneSpaceDeformBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const ENTRY_BLOCK* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(currentBlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
		for (int i = 0; i < ENTRY_BLOCK::NUM_VERTICES; ++i)
		{
			const unsigned int vertexIndex = currentBlendBlock->m_vertexIndices[i];
			hkVector4f position;
			position.setZero();
			typename NORM_COMP::VertexData normal;
			normal.initBlend();
			typename TANG_COMP::VertexData tangent;
			tangent.initBlend();
			typename BITANG_COMP::VertexData biTangent;
			biTangent.initBlend();
			for (int j = 0; j < ENTRY_BLOCK::NUM_BONES; ++j)
			{
				const hkMatrix4f& m = compositeMatrices[*boneIndices];
				typename NORM_COMP::BlendData normalBlend;
				normalBlock.unpack(normalBlend);
				typename TANG_COMP::BlendData tangentBlend;
				tangentBlock.unpack(tangentBlend);
				typename BITANG_COMP::BlendData biTangentBlend;
				biTangentBlock.unpack(biTangentBlend);
				hkVector4f posTransformed;
				m.multiplyVector(*localPosition, posTransformed);
				normalBlend.transform(m);
				tangentBlend.transform(m);
				biTangentBlend.transform(m);
				position.add(posTransformed);
				normal.blend(normalBlend);
				tangent.blend(tangentBlend);
				biTangent.blend(biTangentBlend);
				++localPosition;
				normalBlock.next();
				tangentBlock.next();
				biTangentBlock.next();
				++boneIndices;
			}
			positionAccess.store(vertexIndex, position);
			normalAccess.store(vertexIndex, normal);
			tangentAccess.store(vertexIndex, tangent);
			biTangentAccess.store(vertexIndex, biTangent);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static __forceinline void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(current1BlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
		for (int i = 0; i < 16; ++i)
		{
			const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
			const hkMatrix4f& m = compositeMatrices[*boneIndices];
			typename NORM_COMP::BlendData normalBlend;
			normalBlock.unpack(normalBlend);
			typename TANG_COMP::BlendData tangentBlend;
			tangentBlock.unpack(tangentBlend);
			typename BITANG_COMP::BlendData biTangentBlend;
			biTangentBlock.unpack(biTangentBlend);
			hkVector4f posTransformed;
			m.multiplyVector(*localPosition, posTransformed);
			normalBlend.transform(m);
			tangentBlend.transform(m);
			biTangentBlend.transform(m);
			++localPosition;
			normalBlock.next();
			tangentBlock.next();
			biTangentBlock.next();
			++boneIndices;
			positionAccess.store(vertexIndex, posTransformed);
			normalAccess.store(vertexIndex, normalBlend);
			tangentAccess.store(vertexIndex, tangentBlend);
			biTangentAccess.store(vertexIndex, biTangentBlend);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	void _boneSpaceDeformCpu(
		const LOCAL_BLOCK* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;
};

template <>
void hclBoneSpaceDeformer::_boneSpaceDeformCpu<
	hclBoneSpaceDeformer::LocalBlockPNTB,
	hclNSBoneSpaceDeformer::PackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent>(
	const hclBoneSpaceDeformer::LocalBlockPNTB* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	typedef hclBoneSpaceDeformer::LocalBlockPNTB LOCAL_BLOCK;
	typedef hclNSBoneSpaceDeformer::PackedBlockData BLOCK_DATA;
	typedef hclNSBoneSpaceDeformer::SIMDComponent POS_COMP;
	typedef hclNSBoneSpaceDeformer::SIMDComponent NORM_COMP;
	typedef hclNSBoneSpaceDeformer::SIMDComponent TANG_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent BITANG_COMP;
	hkMonitorStream* _timerStreamPtr = hkMonitorStream::getInstancePtr();
	hkTimerBeginBoneSpace(*_timerStreamPtr);
	hkTimeFunctionHelper _timerHelper(_timerStreamPtr);

	const hkUint8* controlByte = m_controlBytes.begin();
	const FourBlendEntryBlock* current4BlendBlock = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* current3BlendBlock = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* current2BlendBlock = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* current1BlendBlock = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	POS_COMP positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NORM_COMP normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TANG_COMP tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BITANG_COMP biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);
		switch (*controlByte)
		{
		case 0:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current4BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current4BlendBlock);
			break;
		case 1:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current3BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current3BlendBlock);
			break;
		case 2:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current2BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current2BlendBlock);
			break;
		case 3:
			_boneSpaceDeformOneBlendBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current1BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current1BlendBlock);
			break;
		case 4:
			positionAccess.nextBatch();
			normalAccess.nextBatch();
			tangentAccess.nextBatch();
			biTangentAccess.nextBatch();
			break;
		default:
			break;
		}
		++controlByte;
	}
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e7bdc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_3 {
// src: PC_PDB_2019 0x141e7bdc0
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
	__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
	extern unsigned long hkMonitorStream_m_instance;
}

class hkMonitorStream
{
public:
	static __forceinline hkMonitorStream* getInstancePtr()
	{
		return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline char* getEnd() { return m_end; }
	__forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
	__forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	__forceinline void setEnd(char* ptr) { m_end = ptr; }

	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;

	typedef hkUint32 TimerValue;

	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		TimerValue m_time0;
		TimerValue m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<hkUint32>(__rdtsc());
		}
	};
};

class hkTimeFunctionHelper
{
public:
	__forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
	__forceinline ~hkTimeFunctionHelper()
	{
		if (m_streamPtr->memoryAvailable())
		{
			hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
			h->m_commandAndMonitor = "Et";
			h->setTime();
			m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
	hkMonitorStream* m_streamPtr;
};

static __forceinline void hkTimerBeginBoneSpace(hkMonitorStream& stream)
{
	if (stream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
		h->m_commandAndMonitor = "TtBone Space Deformer";
		h->setTime();
		stream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

struct hclTriangleBuffer
{
	const void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject
{
public:
	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	unsigned int m_currentShadowIndex;
};

struct hclBufferUtils
{
	static __forceinline hkVector4f& accessVectorSIMD(const hclVectorBuffer& buffer, unsigned int index)
	{
		return *hkAddByteOffset(static_cast<hkVector4f*>(buffer.m_bufferStart), index * buffer.m_stride);
	}
	static __forceinline void setVector(const hclVectorBuffer& buffer, unsigned int index, const hkVector4f& v)
	{
		hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(buffer.m_bufferStart), index * buffer.m_stride);
		v.store<3, HK_IO_NATIVE_ALIGNED>(ptr);
	}
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, unsigned short, unsigned short) {}
		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
		__forceinline void nextBatch() {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			// Q14: explicit destination temporary preserving transformDirection semantics
			__forceinline void transform(const hkMatrix4f& m)
			{
				hkVector4f tmp;
				m.transformDirection(m_component, tmp);
				m_component = tmp;
			}
			__forceinline void transform2(const hkMatrix4f& m)
			{
				hkVector4f tmp = m_component;
				m.transformDirection(tmp, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* packed) : m_currentPacked(packed) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			m_currentPacked->unpack(blendData.m_component);
		}
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* unpacked) : m_currentUnpacked(unpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			blendData.m_component = *m_currentUnpacked;
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			hclBufferUtils::accessVectorSIMD(m_vectorBuffer, vertexIndex) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			hclBufferUtils::accessVectorSIMD(m_vectorBuffer, vertexIndex) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			hclBufferUtils::accessVectorSIMD(m_vectorBuffer, vertexIndex) = v;
		}

		__forceinline void nextBatch() {}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			hclBufferUtils::setVector(m_vectorBuffer, vertexIndex, vertexData.m_blendValue);
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			hclBufferUtils::setVector(m_vectorBuffer, vertexIndex, blendData.m_component);
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			hclBufferUtils::setVector(m_vectorBuffer, vertexIndex, v);
		}

		__forceinline void nextBatch() {}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BONES = 2 };
		unsigned short m_vertexIndices[8];
		unsigned short m_boneIndices[16];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BONES = 3 };
		unsigned short m_vertexIndices[5];
		unsigned short m_boneIndices[15];
		unsigned char m_padding[8];
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BONES = 4 };
		unsigned short m_vertexIndices[4];
		unsigned short m_boneIndices[16];
		unsigned char m_padding[8];
	};

	struct LocalBlockPNTB
	{
		hkVector4f m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
	};

	static __forceinline const hkPackedVector3* getLocalNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkPackedVector3* getLocalTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkPackedVector3* getLocalBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<unsigned char, hkContainerHeapAllocator> m_controlBytes;
	unsigned short m_startVertexIndex;
	unsigned short m_endVertexIndex;
	unsigned short m_batchSizeSpu;
	hkBool m_partialWrite;

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
	static __forceinline void _boneSpaceDeformBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const ENTRY_BLOCK* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(currentBlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
		for (int i = 0; i < ENTRY_BLOCK::NUM_VERTICES; ++i)
		{
			const unsigned int vertexIndex = currentBlendBlock->m_vertexIndices[i];
			hkVector4f position;
			position.setZero();
			typename NORM_COMP::VertexData normal;
			normal.initBlend();
			typename TANG_COMP::VertexData tangent;
			tangent.initBlend();
			typename BITANG_COMP::VertexData biTangent;
			biTangent.initBlend();
			for (int j = 0; j < ENTRY_BLOCK::NUM_BONES; ++j)
			{
				const hkMatrix4f& m = compositeMatrices[*boneIndices];
				typename NORM_COMP::BlendData normalBlend;
				normalBlock.unpack(normalBlend);
				typename TANG_COMP::BlendData tangentBlend;
				tangentBlock.unpack(tangentBlend);
				typename BITANG_COMP::BlendData biTangentBlend;
				biTangentBlock.unpack(biTangentBlend);
				hkVector4f posTransformed;
				m.multiplyVector(*localPosition, posTransformed);
				normalBlend.transform(m);
				tangentBlend.transform(m);
				biTangentBlend.transform(m);
				position.add(posTransformed);
				normal.blend(normalBlend);
				tangent.blend(tangentBlend);
				biTangent.blend(biTangentBlend);
				++localPosition;
				normalBlock.next();
				tangentBlock.next();
				biTangentBlock.next();
				++boneIndices;
			}
			positionAccess.store(vertexIndex, position);
			normalAccess.store(vertexIndex, normal);
			tangentAccess.store(vertexIndex, tangent);
			biTangentAccess.store(vertexIndex, biTangent);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static __forceinline void _boneSpaceDeformBlock4(
		const LOCAL_BLOCK* currentBlendValues,
		const FourBlendEntryBlock* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(currentBlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
		for (int i = 0; i < FourBlendEntryBlock::NUM_VERTICES; ++i)
		{
			const unsigned int vertexIndex = currentBlendBlock->m_vertexIndices[i];
			hkVector4f position;
			position.setZero();
			typename NORM_COMP::VertexData normal;
			normal.initBlend();
			typename TANG_COMP::VertexData tangent;
			tangent.initBlend();
			typename BITANG_COMP::VertexData biTangent;
			biTangent.initBlend();
			for (int j = 0; j < FourBlendEntryBlock::NUM_BONES; ++j)
			{
				const hkMatrix4f& m = compositeMatrices[*boneIndices];
				typename NORM_COMP::BlendData normalBlend;
				normalBlock.unpack(normalBlend);
				typename TANG_COMP::BlendData tangentBlend;
				tangentBlock.unpack(tangentBlend);
				typename BITANG_COMP::BlendData biTangentBlend;
				biTangentBlock.unpack(biTangentBlend);
				hkVector4f posTransformed;
				m.multiplyVector(*localPosition, posTransformed);
				normalBlend.transform(m);
				tangentBlend.transform(m);
				// Q14: input temporary form matching biTangent column tie-break
				biTangentBlend.transform2(m);
				position.add(posTransformed);
				normal.blend(normalBlend);
				tangent.blend(tangentBlend);
				biTangent.blend(biTangentBlend);
				++localPosition;
				normalBlock.next();
				tangentBlock.next();
				biTangentBlock.next();
				++boneIndices;
			}
			positionAccess.store(vertexIndex, position);
			normalAccess.store(vertexIndex, normal);
			tangentAccess.store(vertexIndex, tangent);
			biTangentAccess.store(vertexIndex, biTangent);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static __forceinline void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(current1BlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
		for (int i = 0; i < 16; ++i)
		{
			const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
			const hkMatrix4f& m = compositeMatrices[*boneIndices];
			typename NORM_COMP::BlendData normalBlend;
			normalBlock.unpack(normalBlend);
			typename TANG_COMP::BlendData tangentBlend;
			tangentBlock.unpack(tangentBlend);
			typename BITANG_COMP::BlendData biTangentBlend;
			biTangentBlock.unpack(biTangentBlend);
			hkVector4f posTransformed;
			m.multiplyVector(*localPosition, posTransformed);
			normalBlend.transform(m);
			tangentBlend.transform(m);
			biTangentBlend.transform(m);
			++localPosition;
			normalBlock.next();
			tangentBlock.next();
			biTangentBlock.next();
			++boneIndices;
			positionAccess.store(vertexIndex, posTransformed);
			normalAccess.store(vertexIndex, normalBlend);
			tangentAccess.store(vertexIndex, tangentBlend);
			biTangentAccess.store(vertexIndex, biTangentBlend);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	void _boneSpaceDeformCpu(
		const LOCAL_BLOCK* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;
};

template <>
void hclBoneSpaceDeformer::_boneSpaceDeformCpu<
	hclBoneSpaceDeformer::LocalBlockPNTB,
	hclNSBoneSpaceDeformer::PackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent>(
	const hclBoneSpaceDeformer::LocalBlockPNTB* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	typedef hclBoneSpaceDeformer::LocalBlockPNTB LOCAL_BLOCK;
	typedef hclNSBoneSpaceDeformer::PackedBlockData BLOCK_DATA;
	typedef hclNSBoneSpaceDeformer::SIMDComponent POS_COMP;
	typedef hclNSBoneSpaceDeformer::SIMDComponent NORM_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent TANG_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent BITANG_COMP;
	hkMonitorStream* _timerStreamPtr = hkMonitorStream::getInstancePtr();
	hkTimerBeginBoneSpace(*_timerStreamPtr);
	hkTimeFunctionHelper _timerHelper(_timerStreamPtr);

	const hkUint8* controlByte = m_controlBytes.begin();
	const FourBlendEntryBlock* current4BlendBlock = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* current3BlendBlock = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* current2BlendBlock = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* current1BlendBlock = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	POS_COMP positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NORM_COMP normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TANG_COMP tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BITANG_COMP biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);
		switch (*controlByte)
		{
		case 0:
			_boneSpaceDeformBlock4<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current4BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current4BlendBlock);
			break;
		case 1:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current3BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current3BlendBlock);
			break;
		case 2:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current2BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current2BlendBlock);
			break;
		case 3:
			_boneSpaceDeformOneBlendBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current1BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current1BlendBlock);
			break;
		case 4:
			positionAccess.nextBatch();
			normalAccess.nextBatch();
			tangentAccess.nextBatch();
			biTangentAccess.nextBatch();
			break;
		default:
			break;
		}
		++controlByte;
	}
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_3
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e7c960
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_4 {
// src: PC_PDB_2019 0x141e7c960
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
	__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
	extern unsigned long hkMonitorStream_m_instance;
}

class hkMonitorStream
{
public:
	static __forceinline hkMonitorStream* getInstancePtr()
	{
		return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline char* getEnd() { return m_end; }
	__forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
	__forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	__forceinline void setEnd(char* ptr) { m_end = ptr; }

	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;

	typedef hkUint32 TimerValue;

	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		TimerValue m_time0;
		TimerValue m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<hkUint32>(__rdtsc());
		}
	};
};

class hkTimeFunctionHelper
{
public:
	__forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
	__forceinline ~hkTimeFunctionHelper()
	{
		if (m_streamPtr->memoryAvailable())
		{
			hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
			h->m_commandAndMonitor = "Et";
			h->setTime();
			m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
	hkMonitorStream* m_streamPtr;
};

static __forceinline void hkTimerBeginBoneSpace(hkMonitorStream& stream)
{
	if (stream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
		h->m_commandAndMonitor = "TtBone Space Deformer";
		h->setTime();
		stream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

struct hclTriangleBuffer
{
	const void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject
{
public:
	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	unsigned int m_currentShadowIndex;
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, unsigned short, unsigned short) {}
		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
		__forceinline void nextBatch() {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* packed) : m_currentPacked(packed) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			m_currentPacked->unpack(blendData.m_component);
		}
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* unpacked) : m_currentUnpacked(unpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			blendData.m_component = *m_currentUnpacked;
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = v;
		}

		__forceinline void nextBatch() {}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			hkFloat32* p = hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride);
			_mm_store_sd(reinterpret_cast<double*>(p), _mm_castps_pd(vertexData.m_blendValue.m_quad));
			_mm_store_ss(p + 2, _mm_movehl_ps(vertexData.m_blendValue.m_quad, vertexData.m_blendValue.m_quad));
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			hkFloat32* p = hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride);
			_mm_store_sd(reinterpret_cast<double*>(p), _mm_castps_pd(blendData.m_component.m_quad));
			_mm_store_ss(p + 2, _mm_movehl_ps(blendData.m_component.m_quad, blendData.m_component.m_quad));
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			hkFloat32* p = hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride);
			_mm_store_sd(reinterpret_cast<double*>(p), _mm_castps_pd(v.m_quad));
			_mm_store_ss(p + 2, _mm_movehl_ps(v.m_quad, v.m_quad));
		}

		__forceinline void nextBatch() {}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BONES = 2 };
		unsigned short m_vertexIndices[8];
		unsigned short m_boneIndices[16];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BONES = 3 };
		unsigned short m_vertexIndices[5];
		unsigned short m_boneIndices[15];
		unsigned char m_padding[8];
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BONES = 4 };
		unsigned short m_vertexIndices[4];
		unsigned short m_boneIndices[16];
		unsigned char m_padding[8];
	};

	struct LocalBlockPNTB
	{
		hkVector4f m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
	};

	static __forceinline const hkPackedVector3* getLocalNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkPackedVector3* getLocalTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkPackedVector3* getLocalBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<unsigned char, hkContainerHeapAllocator> m_controlBytes;
	unsigned short m_startVertexIndex;
	unsigned short m_endVertexIndex;
	unsigned short m_batchSizeSpu;
	hkBool m_partialWrite;

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
	static __forceinline void _boneSpaceDeformBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const ENTRY_BLOCK* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(currentBlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
		for (int i = 0; i < ENTRY_BLOCK::NUM_VERTICES; ++i)
		{
			const unsigned int vertexIndex = currentBlendBlock->m_vertexIndices[i];
			hkVector4f position;
			position.setZero();
			typename NORM_COMP::VertexData normal;
			normal.initBlend();
			typename TANG_COMP::VertexData tangent;
			tangent.initBlend();
			typename BITANG_COMP::VertexData biTangent;
			biTangent.initBlend();
			for (int j = 0; j < ENTRY_BLOCK::NUM_BONES; ++j)
			{
				const hkMatrix4f& m = compositeMatrices[*boneIndices];
				typename NORM_COMP::BlendData normalBlend;
				normalBlock.unpack(normalBlend);
				typename TANG_COMP::BlendData tangentBlend;
				tangentBlock.unpack(tangentBlend);
				typename BITANG_COMP::BlendData biTangentBlend;
				biTangentBlock.unpack(biTangentBlend);
				hkVector4f posTransformed;
				m.multiplyVector(*localPosition, posTransformed);
				normalBlend.transform(m);
				tangentBlend.transform(m);
				biTangentBlend.transform(m);
				position.add(posTransformed);
				normal.blend(normalBlend);
				tangent.blend(tangentBlend);
				biTangent.blend(biTangentBlend);
				++localPosition;
				normalBlock.next();
				tangentBlock.next();
				biTangentBlock.next();
				++boneIndices;
			}
			positionAccess.store(vertexIndex, position);
			normalAccess.store(vertexIndex, normal);
			tangentAccess.store(vertexIndex, tangent);
			biTangentAccess.store(vertexIndex, biTangent);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static __forceinline void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(current1BlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
		for (int i = 0; i < 16; ++i)
		{
			const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
			const hkMatrix4f& m = compositeMatrices[*boneIndices];
			typename NORM_COMP::BlendData normalBlend;
			normalBlock.unpack(normalBlend);
			typename TANG_COMP::BlendData tangentBlend;
			tangentBlock.unpack(tangentBlend);
			typename BITANG_COMP::BlendData biTangentBlend;
			biTangentBlock.unpack(biTangentBlend);
			hkVector4f posTransformed;
			m.multiplyVector(*localPosition, posTransformed);
			normalBlend.transform(m);
			tangentBlend.transform(m);
			biTangentBlend.transform(m);
			++localPosition;
			normalBlock.next();
			tangentBlock.next();
			biTangentBlock.next();
			++boneIndices;
			positionAccess.store(vertexIndex, posTransformed);
			normalAccess.store(vertexIndex, normalBlend);
			tangentAccess.store(vertexIndex, tangentBlend);
			biTangentAccess.store(vertexIndex, biTangentBlend);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	void _boneSpaceDeformCpu(
		const LOCAL_BLOCK* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;
};

template <>
void hclBoneSpaceDeformer::_boneSpaceDeformCpu<
	hclBoneSpaceDeformer::LocalBlockPNTB,
	hclNSBoneSpaceDeformer::PackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent>(
	const hclBoneSpaceDeformer::LocalBlockPNTB* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	typedef hclBoneSpaceDeformer::LocalBlockPNTB LOCAL_BLOCK;
	typedef hclNSBoneSpaceDeformer::PackedBlockData BLOCK_DATA;
	typedef hclNSBoneSpaceDeformer::SIMDComponent POS_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent NORM_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent TANG_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent BITANG_COMP;
	hkMonitorStream* _timerStreamPtr = hkMonitorStream::getInstancePtr();
	hkTimerBeginBoneSpace(*_timerStreamPtr);
	hkTimeFunctionHelper _timerHelper(_timerStreamPtr);

	const hkUint8* controlByte = m_controlBytes.begin();
	const FourBlendEntryBlock* current4BlendBlock = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* current3BlendBlock = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* current2BlendBlock = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* current1BlendBlock = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	POS_COMP positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NORM_COMP normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TANG_COMP tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BITANG_COMP biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);
		switch (*controlByte)
		{
		case 0:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current4BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current4BlendBlock);
			break;
		case 1:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current3BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current3BlendBlock);
			break;
		case 2:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current2BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current2BlendBlock);
			break;
		case 3:
			_boneSpaceDeformOneBlendBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current1BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current1BlendBlock);
			break;
		case 4:
			positionAccess.nextBatch();
			normalAccess.nextBatch();
			tangentAccess.nextBatch();
			biTangentAccess.nextBatch();
			break;
		default:
			break;
		}
		++controlByte;
	}
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e7d510
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent {
// src: PC_PDB_2019 0x141e7d510
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
	__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
	extern unsigned long hkMonitorStream_m_instance;
}

class hkMonitorStream
{
public:
	static __forceinline hkMonitorStream* getInstancePtr()
	{
		return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline char* getEnd() { return m_end; }
	__forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
	__forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	__forceinline void setEnd(char* ptr) { m_end = ptr; }

	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;

	typedef hkUint32 TimerValue;

	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		TimerValue m_time0;
		TimerValue m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<hkUint32>(__rdtsc());
		}
	};
};

class hkTimeFunctionHelper
{
public:
	__forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
	__forceinline ~hkTimeFunctionHelper()
	{
		if (m_streamPtr->memoryAvailable())
		{
			hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
			h->m_commandAndMonitor = "Et";
			h->setTime();
			m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
	hkMonitorStream* m_streamPtr;
};

static __forceinline void hkTimerBeginBoneSpace(hkMonitorStream& stream)
{
	if (stream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
		h->m_commandAndMonitor = "TtBone Space Deformer";
		h->setTime();
		stream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

struct hclTriangleBuffer
{
	const void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject
{
public:
	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	unsigned int m_currentShadowIndex;
};

struct hclBufferUtils
{
	static __forceinline hkVector4f& accessVectorSIMD(const hclVectorBuffer& buffer, unsigned int index)
	{
		return *hkAddByteOffset(static_cast<hkVector4f*>(buffer.m_bufferStart), index * buffer.m_stride);
	}
	static __forceinline void setVector(const hclVectorBuffer& buffer, unsigned int index, const hkVector4f& v)
	{
		hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(buffer.m_bufferStart), index * buffer.m_stride);
		v.store<3, HK_IO_NATIVE_ALIGNED>(ptr);
	}
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, unsigned short, unsigned short) {}
		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
		__forceinline void nextBatch() {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* packed) : m_currentPacked(packed) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			m_currentPacked->unpack(blendData.m_component);
		}
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* unpacked) : m_currentUnpacked(unpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			blendData.m_component = *m_currentUnpacked;
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			hclBufferUtils::accessVectorSIMD(m_vectorBuffer, vertexIndex) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			hclBufferUtils::accessVectorSIMD(m_vectorBuffer, vertexIndex) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			hclBufferUtils::accessVectorSIMD(m_vectorBuffer, vertexIndex) = v;
		}

		__forceinline void nextBatch() {}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			hclBufferUtils::setVector(m_vectorBuffer, vertexIndex, vertexData.m_blendValue);
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			hclBufferUtils::setVector(m_vectorBuffer, vertexIndex, blendData.m_component);
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			hclBufferUtils::setVector(m_vectorBuffer, vertexIndex, v);
		}

		__forceinline void nextBatch() {}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BONES = 2 };
		unsigned short m_vertexIndices[8];
		unsigned short m_boneIndices[16];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BONES = 3 };
		unsigned short m_vertexIndices[5];
		unsigned short m_boneIndices[15];
		unsigned char m_padding[8];
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BONES = 4 };
		unsigned short m_vertexIndices[4];
		unsigned short m_boneIndices[16];
		unsigned char m_padding[8];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<unsigned char, hkContainerHeapAllocator> m_controlBytes;
	unsigned short m_startVertexIndex;
	unsigned short m_endVertexIndex;
	unsigned short m_batchSizeSpu;
	hkBool m_partialWrite;

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
	static __forceinline void _boneSpaceDeformBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const ENTRY_BLOCK* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(currentBlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
		for (int i = 0; i < ENTRY_BLOCK::NUM_VERTICES; ++i)
		{
			const unsigned int vertexIndex = currentBlendBlock->m_vertexIndices[i];
			hkVector4f position;
			position.setZero();
			typename NORM_COMP::VertexData normal;
			normal.initBlend();
			typename TANG_COMP::VertexData tangent;
			tangent.initBlend();
			typename BITANG_COMP::VertexData biTangent;
			biTangent.initBlend();
			for (int j = 0; j < ENTRY_BLOCK::NUM_BONES; ++j)
			{
				const hkMatrix4f& m = compositeMatrices[*boneIndices];
				typename NORM_COMP::BlendData normalBlend;
				normalBlock.unpack(normalBlend);
				typename TANG_COMP::BlendData tangentBlend;
				tangentBlock.unpack(tangentBlend);
				typename BITANG_COMP::BlendData biTangentBlend;
				biTangentBlock.unpack(biTangentBlend);
				hkVector4f posTransformed;
				m.multiplyVector(*localPosition, posTransformed);
				normalBlend.transform(m);
				tangentBlend.transform(m);
				// Q14: explicit Havok transformDirection column order for 3-bone block tie-break
				if (ENTRY_BLOCK::NUM_BONES == 3)
				{
					const hkVector4f col1 = m.getColumn<1>();
					const hkVector4f col0 = m.getColumn<0>();
					const hkVector4f col2 = m.getColumn<2>();
					hkVector4f t;
					t.setMul(biTangentBlend.m_component.getComponent<1>(), col1);
					t.addMul(biTangentBlend.m_component.getComponent<0>(), col0);
					t.addMul(biTangentBlend.m_component.getComponent<2>(), col2);
					biTangentBlend.m_component = t;
				}
				else
				{
					biTangentBlend.transform(m);
				}
				position.add(posTransformed);
				normal.blend(normalBlend);
				tangent.blend(tangentBlend);
				biTangent.blend(biTangentBlend);
				++localPosition;
				normalBlock.next();
				tangentBlock.next();
				biTangentBlock.next();
				++boneIndices;
			}
			positionAccess.store(vertexIndex, position);
			normalAccess.store(vertexIndex, normal);
			tangentAccess.store(vertexIndex, tangent);
			biTangentAccess.store(vertexIndex, biTangent);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static __forceinline void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(current1BlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
		for (int i = 0; i < 16; ++i)
		{
			const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
			const hkMatrix4f& m = compositeMatrices[*boneIndices];
			typename NORM_COMP::BlendData normalBlend;
			normalBlock.unpack(normalBlend);
			typename TANG_COMP::BlendData tangentBlend;
			tangentBlock.unpack(tangentBlend);
			typename BITANG_COMP::BlendData biTangentBlend;
			biTangentBlock.unpack(biTangentBlend);
			hkVector4f posTransformed;
			m.multiplyVector(*localPosition, posTransformed);
			normalBlend.transform(m);
			tangentBlend.transform(m);
			biTangentBlend.transform(m);
			++localPosition;
			normalBlock.next();
			tangentBlock.next();
			biTangentBlock.next();
			++boneIndices;
			positionAccess.store(vertexIndex, posTransformed);
			normalAccess.store(vertexIndex, normalBlend);
			tangentAccess.store(vertexIndex, tangentBlend);
			biTangentAccess.store(vertexIndex, biTangentBlend);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	void _boneSpaceDeformCpu(
		const LOCAL_BLOCK* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;
};

template <>
void hclBoneSpaceDeformer::_boneSpaceDeformCpu<
	hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	typedef hclBoneSpaceDeformer::LocalBlockUnpackedPNTB LOCAL_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;
	typedef hclNSBoneSpaceDeformer::FloatComponent POS_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent NORM_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent TANG_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent BITANG_COMP;
	hkMonitorStream* _timerStreamPtr = hkMonitorStream::getInstancePtr();
	hkTimerBeginBoneSpace(*_timerStreamPtr);
	hkTimeFunctionHelper _timerHelper(_timerStreamPtr);

	const hkUint8* controlByte = m_controlBytes.begin();
	const FourBlendEntryBlock* current4BlendBlock = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* current3BlendBlock = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* current2BlendBlock = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* current1BlendBlock = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	POS_COMP positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NORM_COMP normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TANG_COMP tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BITANG_COMP biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);
		switch (*controlByte)
		{
		case 0:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current4BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current4BlendBlock);
			break;
		case 1:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current3BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current3BlendBlock);
			break;
		case 2:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current2BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current2BlendBlock);
			break;
		case 3:
			_boneSpaceDeformOneBlendBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current1BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current1BlendBlock);
			break;
		case 4:
			positionAccess.nextBatch();
			normalAccess.nextBatch();
			tangentAccess.nextBatch();
			biTangentAccess.nextBatch();
			break;
		default:
			break;
		}
		++controlByte;
	}
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e7dfa0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu {
// src: PC_PDB_2019 0x141e7dfa0
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
	__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
	extern unsigned long hkMonitorStream_m_instance;
}

class hkMonitorStream
{
public:
	static __forceinline hkMonitorStream* getInstancePtr()
	{
		return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline char* getEnd() { return m_end; }
	__forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
	__forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	__forceinline void setEnd(char* ptr) { m_end = ptr; }

	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;

	typedef hkUint32 TimerValue;

	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		TimerValue m_time0;
		TimerValue m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<hkUint32>(__rdtsc());
		}
	};
};

class hkTimeFunctionHelper
{
public:
	__forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
	__forceinline ~hkTimeFunctionHelper()
	{
		if (m_streamPtr->memoryAvailable())
		{
			hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
			h->m_commandAndMonitor = "Et";
			h->setTime();
			m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
	hkMonitorStream* m_streamPtr;
};

static __forceinline void hkTimerBeginBoneSpace(hkMonitorStream& stream)
{
	if (stream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
		h->m_commandAndMonitor = "TtBone Space Deformer";
		h->setTime();
		stream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

struct hclTriangleBuffer
{
	const void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject
{
public:
	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	unsigned int m_currentShadowIndex;
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, unsigned short, unsigned short) {}
		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
		__forceinline void nextBatch() {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* packed) : m_currentPacked(packed) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			m_currentPacked->unpack(blendData.m_component);
		}
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* unpacked) : m_currentUnpacked(unpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			blendData.m_component = *m_currentUnpacked;
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = v;
		}

		__forceinline void nextBatch() {}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			vertexData.m_blendValue.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			blendData.m_component.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			v.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void nextBatch() {}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BONES = 2 };
		unsigned short m_vertexIndices[8];
		unsigned short m_boneIndices[16];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BONES = 3 };
		unsigned short m_vertexIndices[5];
		unsigned short m_boneIndices[15];
		unsigned char m_padding[8];
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BONES = 4 };
		unsigned short m_vertexIndices[4];
		unsigned short m_boneIndices[16];
		unsigned char m_padding[8];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<unsigned char, hkContainerHeapAllocator> m_controlBytes;
	unsigned short m_startVertexIndex;
	unsigned short m_endVertexIndex;
	unsigned short m_batchSizeSpu;
	hkBool m_partialWrite;

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
	static __forceinline void _boneSpaceDeformBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const ENTRY_BLOCK* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(currentBlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
		for (int i = 0; i < ENTRY_BLOCK::NUM_VERTICES; ++i)
		{
			const unsigned int vertexIndex = currentBlendBlock->m_vertexIndices[i];
			hkVector4f position;
			position.setZero();
			typename NORM_COMP::VertexData normal;
			normal.initBlend();
			typename TANG_COMP::VertexData tangent;
			tangent.initBlend();
			typename BITANG_COMP::VertexData biTangent;
			biTangent.initBlend();
			for (int j = 0; j < ENTRY_BLOCK::NUM_BONES; ++j)
			{
				const hkMatrix4f& m = compositeMatrices[*boneIndices];
				typename NORM_COMP::BlendData normalBlend;
				normalBlock.unpack(normalBlend);
				typename TANG_COMP::BlendData tangentBlend;
				tangentBlock.unpack(tangentBlend);
				typename BITANG_COMP::BlendData biTangentBlend;
				biTangentBlock.unpack(biTangentBlend);
				hkVector4f posTransformed;
				m.multiplyVector(*localPosition, posTransformed);
				normalBlend.transform(m);
				tangentBlend.transform(m);
				biTangentBlend.transform(m);
				position.add(posTransformed);
				normal.blend(normalBlend);
				tangent.blend(tangentBlend);
				biTangent.blend(biTangentBlend);
				++localPosition;
				normalBlock.next();
				tangentBlock.next();
				biTangentBlock.next();
				++boneIndices;
			}
			positionAccess.store(vertexIndex, position);
			normalAccess.store(vertexIndex, normal);
			tangentAccess.store(vertexIndex, tangent);
			biTangentAccess.store(vertexIndex, biTangent);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static __forceinline void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(current1BlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
		for (int i = 0; i < 16; ++i)
		{
			const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
			const hkMatrix4f& m = compositeMatrices[*boneIndices];
			typename NORM_COMP::BlendData normalBlend;
			normalBlock.unpack(normalBlend);
			typename TANG_COMP::BlendData tangentBlend;
			tangentBlock.unpack(tangentBlend);
			typename BITANG_COMP::BlendData biTangentBlend;
			biTangentBlock.unpack(biTangentBlend);
			hkVector4f posTransformed;
			m.multiplyVector(*localPosition, posTransformed);
			normalBlend.transform(m);
			tangentBlend.transform(m);
			biTangentBlend.transform(m);
			++localPosition;
			normalBlock.next();
			tangentBlock.next();
			biTangentBlock.next();
			++boneIndices;
			positionAccess.store(vertexIndex, posTransformed);
			normalAccess.store(vertexIndex, normalBlend);
			tangentAccess.store(vertexIndex, tangentBlend);
			biTangentAccess.store(vertexIndex, biTangentBlend);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	void _boneSpaceDeformCpu(
		const LOCAL_BLOCK* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;
};

template <>
void hclBoneSpaceDeformer::_boneSpaceDeformCpu<
	hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	typedef hclBoneSpaceDeformer::LocalBlockUnpackedPNTB LOCAL_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;
	typedef hclNSBoneSpaceDeformer::SIMDComponent POS_COMP;
	typedef hclNSBoneSpaceDeformer::SIMDComponent NORM_COMP;
	typedef hclNSBoneSpaceDeformer::SIMDComponent TANG_COMP;
	typedef hclNSBoneSpaceDeformer::SIMDComponent BITANG_COMP;
	hkMonitorStream* _timerStreamPtr = hkMonitorStream::getInstancePtr();
	hkTimerBeginBoneSpace(*_timerStreamPtr);
	hkTimeFunctionHelper _timerHelper(_timerStreamPtr);

	const hkUint8* controlByte = m_controlBytes.begin();
	const FourBlendEntryBlock* current4BlendBlock = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* current3BlendBlock = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* current2BlendBlock = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* current1BlendBlock = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	POS_COMP positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NORM_COMP normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TANG_COMP tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BITANG_COMP biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);
		switch (*controlByte)
		{
		case 0:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current4BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current4BlendBlock);
			break;
		case 1:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current3BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current3BlendBlock);
			break;
		case 2:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current2BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current2BlendBlock);
			break;
		case 3:
			_boneSpaceDeformOneBlendBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current1BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current1BlendBlock);
			break;
		case 4:
			positionAccess.nextBatch();
			normalAccess.nextBatch();
			tangentAccess.nextBatch();
			biTangentAccess.nextBatch();
			break;
		default:
			break;
		}
		++controlByte;
	}
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e7e990
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_2 {
// src: PC_PDB_2019 0x141e7e990
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
	__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
	extern unsigned long hkMonitorStream_m_instance;
}

class hkMonitorStream
{
public:
	static __forceinline hkMonitorStream* getInstancePtr()
	{
		return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline char* getEnd() { return m_end; }
	__forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
	__forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	__forceinline void setEnd(char* ptr) { m_end = ptr; }

	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;

	typedef hkUint32 TimerValue;

	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		TimerValue m_time0;
		TimerValue m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<hkUint32>(__rdtsc());
		}
	};
};

class hkTimeFunctionHelper
{
public:
	__forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
	__forceinline ~hkTimeFunctionHelper()
	{
		if (m_streamPtr->memoryAvailable())
		{
			hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
			h->m_commandAndMonitor = "Et";
			h->setTime();
			m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
	hkMonitorStream* m_streamPtr;
};

static __forceinline void hkTimerBeginBoneSpace(hkMonitorStream& stream)
{
	if (stream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
		h->m_commandAndMonitor = "TtBone Space Deformer";
		h->setTime();
		stream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

struct hclTriangleBuffer
{
	const void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject
{
public:
	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	unsigned int m_currentShadowIndex;
};

struct hclBufferUtils
{
	static __forceinline hkVector4f& accessVectorSIMD(const hclVectorBuffer& buffer, unsigned int index)
	{
		return *hkAddByteOffset(static_cast<hkVector4f*>(buffer.m_bufferStart), index * buffer.m_stride);
	}
	static __forceinline void setVector(const hclVectorBuffer& buffer, unsigned int index, const hkVector4f& v)
	{
		hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(buffer.m_bufferStart), index * buffer.m_stride);
		v.store<3, HK_IO_NATIVE_ALIGNED>(ptr);
	}
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, unsigned short, unsigned short) {}
		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
		__forceinline void nextBatch() {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* packed) : m_currentPacked(packed) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			m_currentPacked->unpack(blendData.m_component);
		}
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* unpacked) : m_currentUnpacked(unpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			blendData.m_component = *m_currentUnpacked;
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			hclBufferUtils::accessVectorSIMD(m_vectorBuffer, vertexIndex) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			hclBufferUtils::accessVectorSIMD(m_vectorBuffer, vertexIndex) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			hclBufferUtils::accessVectorSIMD(m_vectorBuffer, vertexIndex) = v;
		}

		__forceinline void nextBatch() {}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			hclBufferUtils::setVector(m_vectorBuffer, vertexIndex, vertexData.m_blendValue);
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			hclBufferUtils::setVector(m_vectorBuffer, vertexIndex, blendData.m_component);
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			hclBufferUtils::setVector(m_vectorBuffer, vertexIndex, v);
		}

		__forceinline void nextBatch() {}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BONES = 2 };
		unsigned short m_vertexIndices[8];
		unsigned short m_boneIndices[16];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BONES = 3 };
		unsigned short m_vertexIndices[5];
		unsigned short m_boneIndices[15];
		unsigned char m_padding[8];
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BONES = 4 };
		unsigned short m_vertexIndices[4];
		unsigned short m_boneIndices[16];
		unsigned char m_padding[8];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<unsigned char, hkContainerHeapAllocator> m_controlBytes;
	unsigned short m_startVertexIndex;
	unsigned short m_endVertexIndex;
	unsigned short m_batchSizeSpu;
	hkBool m_partialWrite;

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
	static __forceinline void _boneSpaceDeformBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const ENTRY_BLOCK* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		POS_COMP positionAccess,
		NORM_COMP normalAccess,
		TANG_COMP tangentAccess,
		BITANG_COMP biTangentAccess)
	{
		hkMath::prefetch128(currentBlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
		for (int i = 0; i < ENTRY_BLOCK::NUM_VERTICES; ++i)
		{
			const unsigned int vertexIndex = currentBlendBlock->m_vertexIndices[i];
			hkVector4f position;
			position.setZero();
			typename NORM_COMP::VertexData normal;
			normal.initBlend();
			typename TANG_COMP::VertexData tangent;
			tangent.initBlend();
			typename BITANG_COMP::VertexData biTangent;
			biTangent.initBlend();
			for (int j = 0; j < ENTRY_BLOCK::NUM_BONES; ++j)
			{
				const hkMatrix4f& m = compositeMatrices[*boneIndices];
				typename NORM_COMP::BlendData normalBlend;
				normalBlock.unpack(normalBlend);
				typename TANG_COMP::BlendData tangentBlend;
				tangentBlock.unpack(tangentBlend);
				typename BITANG_COMP::BlendData biTangentBlend;
				biTangentBlock.unpack(biTangentBlend);
				hkVector4f posTransformed;
				m.multiplyVector(*localPosition, posTransformed);
				normalBlend.transform(m);
				tangentBlend.transform(m);
				biTangentBlend.transform(m);
				position.add(posTransformed);
				normal.blend(normalBlend);
				tangent.blend(tangentBlend);
				biTangent.blend(biTangentBlend);
				++localPosition;
				normalBlock.next();
				tangentBlock.next();
				biTangentBlock.next();
				++boneIndices;
			}
			positionAccess.store(vertexIndex, position);
			normalAccess.store(vertexIndex, normal);
			tangentAccess.store(vertexIndex, tangent);
			biTangentAccess.store(vertexIndex, biTangent);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static __forceinline void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		POS_COMP positionAccess,
		NORM_COMP normalAccess,
		TANG_COMP tangentAccess,
		BITANG_COMP biTangentAccess)
	{
		hkMath::prefetch128(current1BlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
		for (int i = 0; i < 16; ++i)
		{
			const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
			const hkMatrix4f& m = compositeMatrices[*boneIndices];
			typename NORM_COMP::BlendData normalBlend;
			normalBlock.unpack(normalBlend);
			typename TANG_COMP::BlendData tangentBlend;
			tangentBlock.unpack(tangentBlend);
			typename BITANG_COMP::BlendData biTangentBlend;
			biTangentBlock.unpack(biTangentBlend);
			hkVector4f posTransformed;
			m.multiplyVector(*localPosition, posTransformed);
			normalBlend.transform(m);
			tangentBlend.transform(m);
			biTangentBlend.transform(m);
			++localPosition;
			normalBlock.next();
			tangentBlock.next();
			biTangentBlock.next();
			++boneIndices;
			positionAccess.store(vertexIndex, posTransformed);
			normalAccess.store(vertexIndex, normalBlend);
			tangentAccess.store(vertexIndex, tangentBlend);
			biTangentAccess.store(vertexIndex, biTangentBlend);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	void _boneSpaceDeformCpu(
		const LOCAL_BLOCK* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;
};

template <>
void hclBoneSpaceDeformer::_boneSpaceDeformCpu<
	hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	typedef hclBoneSpaceDeformer::LocalBlockUnpackedPNTB LOCAL_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;
	typedef hclNSBoneSpaceDeformer::SIMDComponent POS_COMP;
	typedef hclNSBoneSpaceDeformer::SIMDComponent NORM_COMP;
	typedef hclNSBoneSpaceDeformer::SIMDComponent TANG_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent BITANG_COMP;
	hkMonitorStream* _timerStreamPtr = hkMonitorStream::getInstancePtr();
	hkTimerBeginBoneSpace(*_timerStreamPtr);
	hkTimeFunctionHelper _timerHelper(_timerStreamPtr);

	const hkUint8* controlByte = m_controlBytes.begin();
	const FourBlendEntryBlock* current4BlendBlock = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* current3BlendBlock = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* current2BlendBlock = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* current1BlendBlock = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	POS_COMP positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NORM_COMP normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TANG_COMP tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BITANG_COMP biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);
		// Q14: case ordering and by-value policy handles matching codegen tie-breaks
		switch (*controlByte)
		{
		case 3:
			_boneSpaceDeformOneBlendBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current1BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current1BlendBlock);
			break;
		case 2:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current2BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current2BlendBlock);
			break;
		case 1:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current3BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current3BlendBlock);
			break;
		case 0:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current4BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current4BlendBlock);
			break;
		case 4:
			positionAccess.nextBatch();
			normalAccess.nextBatch();
			tangentAccess.nextBatch();
			biTangentAccess.nextBatch();
			break;
		default:
			break;
		}
		++controlByte;
	}
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e7f390
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_3 {
// src: PC_PDB_2019 0x141e7f390
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
	__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
	extern unsigned long hkMonitorStream_m_instance;
}

class hkMonitorStream
{
public:
	static __forceinline hkMonitorStream* getInstancePtr()
	{
		return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline char* getEnd() { return m_end; }
	__forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
	__forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	__forceinline void setEnd(char* ptr) { m_end = ptr; }

	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;

	typedef hkUint32 TimerValue;

	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		TimerValue m_time0;
		TimerValue m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<hkUint32>(__rdtsc());
		}
	};
};

class hkTimeFunctionHelper
{
public:
	__forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
	__forceinline ~hkTimeFunctionHelper()
	{
		if (m_streamPtr->memoryAvailable())
		{
			hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
			h->m_commandAndMonitor = "Et";
			h->setTime();
			m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
	hkMonitorStream* m_streamPtr;
};

static __forceinline void hkTimerBeginBoneSpace(hkMonitorStream& stream)
{
	if (stream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
		h->m_commandAndMonitor = "TtBone Space Deformer";
		h->setTime();
		stream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

struct hclTriangleBuffer
{
	const void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject
{
public:
	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	unsigned int m_currentShadowIndex;
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, unsigned short, unsigned short) {}
		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
		__forceinline void nextBatch() {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* packed) : m_currentPacked(packed) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			m_currentPacked->unpack(blendData.m_component);
		}
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* unpacked) : m_currentUnpacked(unpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			blendData.m_component = *m_currentUnpacked;
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = v;
		}

		__forceinline void nextBatch() {}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			vertexData.m_blendValue.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			blendData.m_component.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			v.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void nextBatch() {}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BONES = 2 };
		unsigned short m_vertexIndices[8];
		unsigned short m_boneIndices[16];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BONES = 3 };
		unsigned short m_vertexIndices[5];
		unsigned short m_boneIndices[15];
		unsigned char m_padding[8];
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BONES = 4 };
		unsigned short m_vertexIndices[4];
		unsigned short m_boneIndices[16];
		unsigned char m_padding[8];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<unsigned char, hkContainerHeapAllocator> m_controlBytes;
	unsigned short m_startVertexIndex;
	unsigned short m_endVertexIndex;
	unsigned short m_batchSizeSpu;
	hkBool m_partialWrite;

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
	static __forceinline void _boneSpaceDeformBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const ENTRY_BLOCK* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(currentBlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
		for (int i = 0; i < ENTRY_BLOCK::NUM_VERTICES; ++i)
		{
			const unsigned int vertexIndex = currentBlendBlock->m_vertexIndices[i];
			hkVector4f position;
			position.setZero();
			typename NORM_COMP::VertexData normal;
			normal.initBlend();
			typename TANG_COMP::VertexData tangent;
			tangent.initBlend();
			typename BITANG_COMP::VertexData biTangent;
			biTangent.initBlend();
			for (int j = 0; j < ENTRY_BLOCK::NUM_BONES; ++j)
			{
				const hkMatrix4f& m = compositeMatrices[*boneIndices];
				typename NORM_COMP::BlendData normalBlend;
				normalBlock.unpack(normalBlend);
				typename TANG_COMP::BlendData tangentBlend;
				tangentBlock.unpack(tangentBlend);
				typename BITANG_COMP::BlendData biTangentBlend;
				biTangentBlock.unpack(biTangentBlend);
				hkVector4f posTransformed;
				m.multiplyVector(*localPosition, posTransformed);
				normalBlend.transform(m);
				tangentBlend.transform(m);
				biTangentBlend.transform(m);
				position.add(posTransformed);
				normal.blend(normalBlend);
				tangent.blend(tangentBlend);
				biTangent.blend(biTangentBlend);
				++localPosition;
				normalBlock.next();
				tangentBlock.next();
				biTangentBlock.next();
				++boneIndices;
			}
			positionAccess.store(vertexIndex, position);
			normalAccess.store(vertexIndex, normal);
			tangentAccess.store(vertexIndex, tangent);
			biTangentAccess.store(vertexIndex, biTangent);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static __forceinline void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(current1BlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
		for (int i = 0; i < 16; ++i)
		{
			const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
			const hkMatrix4f& m = compositeMatrices[*boneIndices];
			typename NORM_COMP::BlendData normalBlend;
			normalBlock.unpack(normalBlend);
			typename TANG_COMP::BlendData tangentBlend;
			tangentBlock.unpack(tangentBlend);
			typename BITANG_COMP::BlendData biTangentBlend;
			biTangentBlock.unpack(biTangentBlend);
			hkVector4f posTransformed;
			m.multiplyVector(*localPosition, posTransformed);
			normalBlend.transform(m);
			tangentBlend.transform(m);
			biTangentBlend.transform(m);
			++localPosition;
			normalBlock.next();
			tangentBlock.next();
			biTangentBlock.next();
			++boneIndices;
			positionAccess.store(vertexIndex, posTransformed);
			normalAccess.store(vertexIndex, normalBlend);
			tangentAccess.store(vertexIndex, tangentBlend);
			biTangentAccess.store(vertexIndex, biTangentBlend);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	void _boneSpaceDeformCpu(
		const LOCAL_BLOCK* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;
};

template <>
void hclBoneSpaceDeformer::_boneSpaceDeformCpu<
	hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	typedef hclBoneSpaceDeformer::LocalBlockUnpackedPNTB LOCAL_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;
	typedef hclNSBoneSpaceDeformer::SIMDComponent POS_COMP;
	typedef hclNSBoneSpaceDeformer::SIMDComponent NORM_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent TANG_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent BITANG_COMP;
	hkMonitorStream* _timerStreamPtr = hkMonitorStream::getInstancePtr();
	hkTimerBeginBoneSpace(*_timerStreamPtr);
	hkTimeFunctionHelper _timerHelper(_timerStreamPtr);

	const hkUint8* controlByte = m_controlBytes.begin();
	const FourBlendEntryBlock* current4BlendBlock = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* current3BlendBlock = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* current2BlendBlock = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* current1BlendBlock = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	POS_COMP positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NORM_COMP normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TANG_COMP tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BITANG_COMP biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);
		switch (*controlByte)
		{
		case 0:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current4BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current4BlendBlock);
			break;
		case 1:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current3BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current3BlendBlock);
			break;
		case 2:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current2BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current2BlendBlock);
			break;
		case 3:
			_boneSpaceDeformOneBlendBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current1BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current1BlendBlock);
			break;
		case 4:
			positionAccess.nextBatch();
			normalAccess.nextBatch();
			tangentAccess.nextBatch();
			biTangentAccess.nextBatch();
			break;
		default:
			break;
		}
		++controlByte;
	}
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_3
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e7fdd0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_4 {
// src: PC_PDB_2019 0x141e7fdd0
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
	__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
	extern unsigned long hkMonitorStream_m_instance;
}

class hkMonitorStream
{
public:
	static __forceinline hkMonitorStream* getInstancePtr()
	{
		return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline char* getEnd() { return m_end; }
	__forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
	__forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	__forceinline void setEnd(char* ptr) { m_end = ptr; }

	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;

	typedef hkUint32 TimerValue;

	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		TimerValue m_time0;
		TimerValue m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<hkUint32>(__rdtsc());
		}
	};
};

class hkTimeFunctionHelper
{
public:
	__forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
	__forceinline ~hkTimeFunctionHelper()
	{
		if (m_streamPtr->memoryAvailable())
		{
			hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
			h->m_commandAndMonitor = "Et";
			h->setTime();
			m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
	hkMonitorStream* m_streamPtr;
};

static __forceinline void hkTimerBeginBoneSpace(hkMonitorStream& stream)
{
	if (stream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
		h->m_commandAndMonitor = "TtBone Space Deformer";
		h->setTime();
		stream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

struct hclTriangleBuffer
{
	const void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject
{
public:
	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	unsigned int m_currentShadowIndex;
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, unsigned short, unsigned short) {}
		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
		__forceinline void nextBatch() {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* packed) : m_currentPacked(packed) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			m_currentPacked->unpack(blendData.m_component);
		}
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* unpacked) : m_currentUnpacked(unpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			blendData.m_component = *m_currentUnpacked;
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = v;
		}

		__forceinline void nextBatch() {}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			vertexData.m_blendValue.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			blendData.m_component.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			v.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void nextBatch() {}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BONES = 2 };
		unsigned short m_vertexIndices[8];
		unsigned short m_boneIndices[16];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BONES = 3 };
		unsigned short m_vertexIndices[5];
		unsigned short m_boneIndices[15];
		unsigned char m_padding[8];
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BONES = 4 };
		unsigned short m_vertexIndices[4];
		unsigned short m_boneIndices[16];
		unsigned char m_padding[8];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<unsigned char, hkContainerHeapAllocator> m_controlBytes;
	unsigned short m_startVertexIndex;
	unsigned short m_endVertexIndex;
	unsigned short m_batchSizeSpu;
	hkBool m_partialWrite;

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
	static __forceinline void _boneSpaceDeformBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const ENTRY_BLOCK* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(currentBlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
		for (int i = 0; i < ENTRY_BLOCK::NUM_VERTICES; ++i)
		{
			const unsigned int vertexIndex = currentBlendBlock->m_vertexIndices[i];
			hkVector4f position;
			position.setZero();
			typename NORM_COMP::VertexData normal;
			normal.initBlend();
			typename TANG_COMP::VertexData tangent;
			tangent.initBlend();
			typename BITANG_COMP::VertexData biTangent;
			biTangent.initBlend();
			for (int j = 0; j < ENTRY_BLOCK::NUM_BONES; ++j)
			{
				const hkMatrix4f& m = compositeMatrices[*boneIndices];
				typename NORM_COMP::BlendData normalBlend;
				normalBlock.unpack(normalBlend);
				typename TANG_COMP::BlendData tangentBlend;
				tangentBlock.unpack(tangentBlend);
				typename BITANG_COMP::BlendData biTangentBlend;
				biTangentBlock.unpack(biTangentBlend);
				hkVector4f posTransformed;
				m.multiplyVector(*localPosition, posTransformed);
				normalBlend.transform(m);
				tangentBlend.transform(m);
				biTangentBlend.transform(m);
				position.add(posTransformed);
				normal.blend(normalBlend);
				tangent.blend(tangentBlend);
				biTangent.blend(biTangentBlend);
				++localPosition;
				normalBlock.next();
				tangentBlock.next();
				biTangentBlock.next();
				++boneIndices;
			}
			positionAccess.store(vertexIndex, position);
			normalAccess.store(vertexIndex, normal);
			tangentAccess.store(vertexIndex, tangent);
			biTangentAccess.store(vertexIndex, biTangent);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static __forceinline void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(current1BlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
		for (int i = 0; i < 16; ++i)
		{
			const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
			const hkMatrix4f& m = compositeMatrices[*boneIndices];
			typename NORM_COMP::BlendData normalBlend;
			normalBlock.unpack(normalBlend);
			typename TANG_COMP::BlendData tangentBlend;
			tangentBlock.unpack(tangentBlend);
			typename BITANG_COMP::BlendData biTangentBlend;
			biTangentBlock.unpack(biTangentBlend);
			hkVector4f posTransformed;
			m.multiplyVector(*localPosition, posTransformed);
			normalBlend.transform(m);
			tangentBlend.transform(m);
			biTangentBlend.transform(m);
			++localPosition;
			normalBlock.next();
			tangentBlock.next();
			biTangentBlock.next();
			++boneIndices;
			positionAccess.store(vertexIndex, posTransformed);
			normalAccess.store(vertexIndex, normalBlend);
			tangentAccess.store(vertexIndex, tangentBlend);
			biTangentAccess.store(vertexIndex, biTangentBlend);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	void _boneSpaceDeformCpu(
		const LOCAL_BLOCK* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;
};

template <>
void hclBoneSpaceDeformer::_boneSpaceDeformCpu<
	hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	typedef hclBoneSpaceDeformer::LocalBlockUnpackedPNTB LOCAL_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;
	typedef hclNSBoneSpaceDeformer::SIMDComponent POS_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent NORM_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent TANG_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent BITANG_COMP;
	hkMonitorStream* _timerStreamPtr = hkMonitorStream::getInstancePtr();
	hkTimerBeginBoneSpace(*_timerStreamPtr);
	hkTimeFunctionHelper _timerHelper(_timerStreamPtr);

	const hkUint8* controlByte = m_controlBytes.begin();
	const FourBlendEntryBlock* current4BlendBlock = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* current3BlendBlock = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* current2BlendBlock = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* current1BlendBlock = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	POS_COMP positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NORM_COMP normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TANG_COMP tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BITANG_COMP biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);
		switch (*controlByte)
		{
		case 0:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current4BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current4BlendBlock);
			break;
		case 1:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current3BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current3BlendBlock);
			break;
		case 2:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current2BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current2BlendBlock);
			break;
		case 3:
			_boneSpaceDeformOneBlendBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current1BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current1BlendBlock);
			break;
		case 4:
			positionAccess.nextBatch();
			normalAccess.nextBatch();
			tangentAccess.nextBatch();
			biTangentAccess.nextBatch();
			break;
		default:
			break;
		}
		++controlByte;
	}
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e80850
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_LocalBlockPNTB_PackedBlockData_FloatComponent {
struct hclVectorBuffer {
    void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint32_t m_flags;
};

static __forceinline void Prefetch128(const void* p)
{
    _mm_prefetch(static_cast<const char*>(p), _MM_HINT_NTA);
}

class hclBoneSpaceDeformer {
public:
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 4, NUM_BLENDS = 4 };
        uint16_t m_vertexIndices[4];
        uint16_t m_boneIndices[16];
        uint64_t m_reserved;
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 5, NUM_BLENDS = 3 };
        uint16_t m_vertexIndices[5];
        uint16_t m_boneIndices[15];
        uint64_t m_reserved;
    };
    struct TwoBlendEntryBlock {
        enum { NUM_VERTICES = 8, NUM_BLENDS = 2 };
        uint16_t m_vertexIndices[8];
        uint16_t m_boneIndices[16];
    };
    struct OneBlendEntryBlock {
        enum { NUM_VERTICES = 16, NUM_BLENDS = 1 };
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[16];
    };
    struct LocalBlockP {
        hkVector4f m_localPosition[16];
    };
    struct LocalBlockPN {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
    };
    struct LocalBlockPNT {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
    };
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct LocalBlockUnpackedP {
        hkVector4f m_localPosition[16];
    };
    struct LocalBlockUnpackedPN {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };
    struct LocalBlockUnpackedPNT {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
    };
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT, class ENTRY>
    static void _boneSpaceDeformBlock(
        const BLOCK* currentBlendValues,
        const ENTRY* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const POS& positionAccess,
        const NRM& normalAccess,
        const TAN& tangentAccess,
        const BIT& biTangentAccess);

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
    static void _boneSpaceDeformOneBlendBlock(
        const BLOCK* currentBlendValues,
        const OneBlendEntryBlock* current1BlendBlock,
        const hkMatrix4f* compositeMatrices,
        const POS& positionAccess,
        const NRM& normalAccess,
        const TAN& tangentAccess,
        const BIT& biTangentAccess);

    hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
    hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
    hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
    hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
    hkArray<uint8_t, hkContainerHeapAllocator> m_controlBytes;
    uint16_t m_startVertexIndex;
    uint16_t m_endVertexIndex;
    uint16_t m_batchSizeSpu;
    hkBool m_partialWrite;
};

namespace hclNSBoneSpaceDeformer {
    struct IgnoreComponent {};
    struct BaseComponent {};

    struct PackedBlockData {
        const hkPackedVector3* m_currentPacked;
        __forceinline explicit PackedBlockData(const hkPackedVector3* p = nullptr)
        {
            m_currentPacked = p;
        }
        __forceinline void unpack(hkVector4f& vOut) const { m_currentPacked->unpack(vOut); }
        __forceinline void next() { m_currentPacked++; }
    };

    struct UnpackedBlockData {
        const hkVector4f* m_currentUnpacked;
        __forceinline explicit UnpackedBlockData(const hkVector4f* p = nullptr)
        {
            m_currentUnpacked = p;
        }
        __forceinline void unpack(hkVector4f& vOut) const { vOut = *m_currentUnpacked; }
        __forceinline void next() { m_currentUnpacked++; }
    };

    struct FloatComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;
        explicit FloatComponent(const hclVectorBuffer& vectorBuffer) : m_vectorBuffer(vectorBuffer) {}
        __forceinline void store(uint32_t vertexIndex, hkVector4fParameter v) const
        {
            hkFloat32* p = reinterpret_cast<hkFloat32*>(
                static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) + m_vectorBuffer.m_stride * vertexIndex);
            v.store<3, HK_IO_BYTE_ALIGNED>(p);
        }
    };

    struct SIMDComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;
        explicit SIMDComponent(const hclVectorBuffer& vectorBuffer) : m_vectorBuffer(vectorBuffer) {}
        __forceinline void store(uint32_t vertexIndex, hkVector4fParameter v) const
        {
            *reinterpret_cast<hkVector4f*>(
                static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) + m_vectorBuffer.m_stride * vertexIndex) = v;
        }
    };
}

// 0x141e80850
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<
    hclBoneSpaceDeformer::LocalBlockPNTB,
    hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::FloatComponent>(
    const LocalBlockPNTB* currentBlendValues,
    const OneBlendEntryBlock* current1BlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
    const hclNSBoneSpaceDeformer::FloatComponent& normalAccess,
    const hclNSBoneSpaceDeformer::FloatComponent& tangentAccess,
    const hclNSBoneSpaceDeformer::FloatComponent& biTangentAccess)
{
    Prefetch128(current1BlendBlock);
    const hkVector4f* localPos = currentBlendValues->m_localPosition;
    hclNSBoneSpaceDeformer::PackedBlockData normalData(currentBlendValues->m_localNormal);
    hclNSBoneSpaceDeformer::PackedBlockData tangentData(currentBlendValues->m_localTangent);
    hclNSBoneSpaceDeformer::PackedBlockData biTangentData(currentBlendValues->m_localBiTangent);
    const uint16_t* bones = current1BlendBlock->m_boneIndices;
    for (int v = 0; v < 16; v++) {
        uint32_t vertexIndex = current1BlendBlock->m_vertexIndices[v];
        const hkMatrix4f& m = compositeMatrices[*bones];
        const hkVector4f& pIn = *localPos;
        hkVector4f nIn; normalData.unpack(nIn);
        hkVector4f tIn; tangentData.unpack(tIn);
        hkVector4f bIn; biTangentData.unpack(bIn);
        hkVector4f pOut; m.multiplyVector(pIn, pOut);
        hkVector4f nOut; m.transformDirection(nIn, nOut);
        hkVector4f tOut; m.transformDirection(tIn, tOut);
        hkVector4f bOut; m.transformDirection(bIn, bOut);
        localPos++;
        normalData.next();
        tangentData.next();
        biTangentData.next();
        bones++;
        positionAccess.store(vertexIndex, pOut);
        normalAccess.store(vertexIndex, nOut);
        tangentAccess.store(vertexIndex, tOut);
        biTangentAccess.store(vertexIndex, bOut);
    }
}
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_LocalBlockPNTB_PackedBlockData_FloatComponent

// @f4 0x141e80ac0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSki {
// src: PC_PDB_2019 0x141e80ac0
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* packed) : m_currentPacked(packed) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			m_currentPacked->unpack(blendData.m_component);
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = v;
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct LocalBlockPNTB
	{
		hkVector4f m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
	};

	static __forceinline const hkPackedVector3* getLocalNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkPackedVector3* getLocalTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkPackedVector3* getLocalBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess);
};

template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock(
	const LOCAL_BLOCK* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const POS_COMP& positionAccess,
	const NORM_COMP& normalAccess,
	const TANG_COMP& tangentAccess,
	const BITANG_COMP& biTangentAccess)
{
	hkMath::prefetch128(current1BlendBlock);
	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
	BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
	BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
	for (int i = 0; i < 16; ++i)
	{
		const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
		const hkMatrix4f& m = compositeMatrices[*boneIndices];
		typename NORM_COMP::BlendData normalBlend;
		normalBlock.unpack(normalBlend);
		typename TANG_COMP::BlendData tangentBlend;
		tangentBlock.unpack(tangentBlend);
		typename BITANG_COMP::BlendData biTangentBlend;
		biTangentBlock.unpack(biTangentBlend);
		hkVector4f posTransformed;
		m.multiplyVector(*localPosition, posTransformed);
		normalBlend.transform(m);
		tangentBlend.transform(m);
		biTangentBlend.transform(m);
		++localPosition;
		normalBlock.next();
		tangentBlock.next();
		biTangentBlock.next();
		++boneIndices;
		positionAccess.store(vertexIndex, posTransformed);
		normalAccess.store(vertexIndex, normalBlend);
		tangentAccess.store(vertexIndex, tangentBlend);
		biTangentAccess.store(vertexIndex, biTangentBlend);
	}
}

template void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<
	hclBoneSpaceDeformer::LocalBlockPNTB,
	hclNSBoneSpaceDeformer::PackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent>(
	const hclBoneSpaceDeformer::LocalBlockPNTB*,
	const hclBoneSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSki
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e80d00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSki_2 {
// src: PC_PDB_2019 0x141e80d00
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* packed) : m_currentPacked(packed) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			m_currentPacked->unpack(blendData.m_component);
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = v;
		}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			vertexData.m_blendValue.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			blendData.m_component.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			v.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct LocalBlockPNTB
	{
		hkVector4f m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
	};

	static __forceinline const hkPackedVector3* getLocalNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkPackedVector3* getLocalTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkPackedVector3* getLocalBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess);
};

template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock(
	const LOCAL_BLOCK* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const POS_COMP& positionAccess,
	const NORM_COMP& normalAccess,
	const TANG_COMP& tangentAccess,
	const BITANG_COMP& biTangentAccess)
{
	hkMath::prefetch128(current1BlendBlock);
	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
	BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
	BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
	for (int i = 0; i < 16; ++i)
	{
		const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
		const hkMatrix4f& m = compositeMatrices[*boneIndices];
		typename NORM_COMP::BlendData normalBlend;
		normalBlock.unpack(normalBlend);
		typename TANG_COMP::BlendData tangentBlend;
		tangentBlock.unpack(tangentBlend);
		typename BITANG_COMP::BlendData biTangentBlend;
		biTangentBlock.unpack(biTangentBlend);
		hkVector4f posTransformed;
		m.multiplyVector(*localPosition, posTransformed);
		normalBlend.transform(m);
		tangentBlend.transform(m);
		biTangentBlend.transform(m);
		++localPosition;
		normalBlock.next();
		tangentBlock.next();
		biTangentBlock.next();
		++boneIndices;
		positionAccess.store(vertexIndex, posTransformed);
		normalAccess.store(vertexIndex, normalBlend);
		tangentAccess.store(vertexIndex, tangentBlend);
		biTangentAccess.store(vertexIndex, biTangentBlend);
	}
}

template void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<
	hclBoneSpaceDeformer::LocalBlockPNTB,
	hclNSBoneSpaceDeformer::PackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent>(
	const hclBoneSpaceDeformer::LocalBlockPNTB*,
	const hclBoneSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSki_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e80f50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSki_3 {
// src: PC_PDB_2019 0x141e80f50
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* packed) : m_currentPacked(packed) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			m_currentPacked->unpack(blendData.m_component);
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = v;
		}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			vertexData.m_blendValue.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			blendData.m_component.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			v.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct LocalBlockPNTB
	{
		hkVector4f m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
	};

	static __forceinline const hkPackedVector3* getLocalNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkPackedVector3* getLocalTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkPackedVector3* getLocalBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess);
};

template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock(
	const LOCAL_BLOCK* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const POS_COMP& positionAccess,
	const NORM_COMP& normalAccess,
	const TANG_COMP& tangentAccess,
	const BITANG_COMP& biTangentAccess)
{
	hkMath::prefetch128(current1BlendBlock);
	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
	BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
	BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
	for (int i = 0; i < 16; ++i)
	{
		const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
		const hkMatrix4f& m = compositeMatrices[*boneIndices];
		typename NORM_COMP::BlendData normalBlend;
		normalBlock.unpack(normalBlend);
		typename TANG_COMP::BlendData tangentBlend;
		tangentBlock.unpack(tangentBlend);
		typename BITANG_COMP::BlendData biTangentBlend;
		biTangentBlock.unpack(biTangentBlend);
		hkVector4f posTransformed;
		m.multiplyVector(*localPosition, posTransformed);
		normalBlend.transform(m);
		tangentBlend.transform(m);
		biTangentBlend.transform(m);
		++localPosition;
		normalBlock.next();
		tangentBlock.next();
		biTangentBlock.next();
		++boneIndices;
		positionAccess.store(vertexIndex, posTransformed);
		normalAccess.store(vertexIndex, normalBlend);
		tangentAccess.store(vertexIndex, tangentBlend);
		biTangentAccess.store(vertexIndex, biTangentBlend);
	}
}

template void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<
	hclBoneSpaceDeformer::LocalBlockPNTB,
	hclNSBoneSpaceDeformer::PackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent>(
	const hclBoneSpaceDeformer::LocalBlockPNTB*,
	const hclBoneSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSki_3
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e811a0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSki_4 {
// src: PC_PDB_2019 0x141e811a0
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* packed) : m_currentPacked(packed) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			m_currentPacked->unpack(blendData.m_component);
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = v;
		}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			vertexData.m_blendValue.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			blendData.m_component.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			v.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct LocalBlockPNTB
	{
		hkVector4f m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
	};

	static __forceinline const hkPackedVector3* getLocalNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkPackedVector3* getLocalTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkPackedVector3* getLocalBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess);
};

template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock(
	const LOCAL_BLOCK* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const POS_COMP& positionAccess,
	const NORM_COMP& normalAccess,
	const TANG_COMP& tangentAccess,
	const BITANG_COMP& biTangentAccess)
{
	hkMath::prefetch128(current1BlendBlock);
	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
	BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
	BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
	for (int i = 0; i < 16; ++i)
	{
		const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
		const hkMatrix4f& m = compositeMatrices[*boneIndices];
		typename NORM_COMP::BlendData normalBlend;
		normalBlock.unpack(normalBlend);
		typename TANG_COMP::BlendData tangentBlend;
		tangentBlock.unpack(tangentBlend);
		typename BITANG_COMP::BlendData biTangentBlend;
		biTangentBlock.unpack(biTangentBlend);
		hkVector4f posTransformed;
		m.multiplyVector(*localPosition, posTransformed);
		normalBlend.transform(m);
		tangentBlend.transform(m);
		biTangentBlend.transform(m);
		++localPosition;
		normalBlock.next();
		tangentBlock.next();
		biTangentBlock.next();
		++boneIndices;
		positionAccess.store(vertexIndex, posTransformed);
		normalAccess.store(vertexIndex, normalBlend);
		tangentAccess.store(vertexIndex, tangentBlend);
		biTangentAccess.store(vertexIndex, biTangentBlend);
	}
}

template void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<
	hclBoneSpaceDeformer::LocalBlockPNTB,
	hclNSBoneSpaceDeformer::PackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent>(
	const hclBoneSpaceDeformer::LocalBlockPNTB*,
	const hclBoneSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSki_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e81400
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent {
// src: PC_PDB_2019 0x141e81400
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* unpacked) : m_currentUnpacked(unpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			blendData.m_component = *m_currentUnpacked;
		}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			vertexData.m_blendValue.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			blendData.m_component.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			v.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess);
};

template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock(
	const LOCAL_BLOCK* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const POS_COMP& positionAccess,
	const NORM_COMP& normalAccess,
	const TANG_COMP& tangentAccess,
	const BITANG_COMP& biTangentAccess)
{
	hkMath::prefetch128(current1BlendBlock);
	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
	BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
	BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
	for (int i = 0; i < 16; ++i)
	{
		const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
		const hkMatrix4f& m = compositeMatrices[*boneIndices];
		typename NORM_COMP::BlendData normalBlend;
		normalBlock.unpack(normalBlend);
		typename TANG_COMP::BlendData tangentBlend;
		tangentBlock.unpack(tangentBlend);
		typename BITANG_COMP::BlendData biTangentBlend;
		biTangentBlock.unpack(biTangentBlend);
		hkVector4f posTransformed;
		m.multiplyVector(*localPosition, posTransformed);
		normalBlend.transform(m);
		tangentBlend.transform(m);
		biTangentBlend.transform(m);
		++localPosition;
		normalBlock.next();
		tangentBlock.next();
		biTangentBlock.next();
		++boneIndices;
		positionAccess.store(vertexIndex, posTransformed);
		normalAccess.store(vertexIndex, normalBlend);
		tangentAccess.store(vertexIndex, tangentBlend);
		biTangentAccess.store(vertexIndex, biTangentBlend);
	}
}

template void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<
	hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclBoneSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e81600
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_hclBoneSpaceSkinPNTBOperatorCpu {
// src: PC_PDB_2019 0x141e81600
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* unpacked) : m_currentUnpacked(unpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			blendData.m_component = *m_currentUnpacked;
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = v;
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess);
};

template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock(
	const LOCAL_BLOCK* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const POS_COMP& positionAccess,
	const NORM_COMP& normalAccess,
	const TANG_COMP& tangentAccess,
	const BITANG_COMP& biTangentAccess)
{
	hkMath::prefetch128(current1BlendBlock);
	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
	BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
	BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
	for (int i = 0; i < 16; ++i)
	{
		const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
		const hkMatrix4f& m = compositeMatrices[*boneIndices];
		typename NORM_COMP::BlendData normalBlend;
		normalBlock.unpack(normalBlend);
		typename TANG_COMP::BlendData tangentBlend;
		tangentBlock.unpack(tangentBlend);
		typename BITANG_COMP::BlendData biTangentBlend;
		biTangentBlock.unpack(biTangentBlend);
		hkVector4f posTransformed;
		m.multiplyVector(*localPosition, posTransformed);
		normalBlend.transform(m);
		tangentBlend.transform(m);
		biTangentBlend.transform(m);
		++localPosition;
		normalBlock.next();
		tangentBlock.next();
		biTangentBlock.next();
		++boneIndices;
		positionAccess.store(vertexIndex, posTransformed);
		normalAccess.store(vertexIndex, normalBlend);
		tangentAccess.store(vertexIndex, tangentBlend);
		biTangentAccess.store(vertexIndex, biTangentBlend);
	}
}

template void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<
	hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclBoneSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_hclBoneSpaceSkinPNTBOperatorCpu
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e817d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_hclBoneSpaceSkinPNTBOperatorCpu_2 {
// src: PC_PDB_2019 0x141e817d0
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* unpacked) : m_currentUnpacked(unpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			blendData.m_component = *m_currentUnpacked;
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = v;
		}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			vertexData.m_blendValue.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			blendData.m_component.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			v.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess);
};

template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock(
	const LOCAL_BLOCK* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const POS_COMP& positionAccess,
	const NORM_COMP& normalAccess,
	const TANG_COMP& tangentAccess,
	const BITANG_COMP& biTangentAccess)
{
	hkMath::prefetch128(current1BlendBlock);
	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
	BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
	BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
	for (int i = 0; i < 16; ++i)
	{
		const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
		const hkMatrix4f& m = compositeMatrices[*boneIndices];
		typename NORM_COMP::BlendData normalBlend;
		normalBlock.unpack(normalBlend);
		typename TANG_COMP::BlendData tangentBlend;
		tangentBlock.unpack(tangentBlend);
		typename BITANG_COMP::BlendData biTangentBlend;
		biTangentBlock.unpack(biTangentBlend);
		hkVector4f posTransformed;
		m.multiplyVector(*localPosition, posTransformed);
		normalBlend.transform(m);
		tangentBlend.transform(m);
		biTangentBlend.transform(m);
		++localPosition;
		normalBlock.next();
		tangentBlock.next();
		biTangentBlock.next();
		++boneIndices;
		positionAccess.store(vertexIndex, posTransformed);
		normalAccess.store(vertexIndex, normalBlend);
		tangentAccess.store(vertexIndex, tangentBlend);
		biTangentAccess.store(vertexIndex, biTangentBlend);
	}
}

template void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<
	hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclBoneSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_hclBoneSpaceSkinPNTBOperatorCpu_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e819b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_hclBoneSpaceSkinPNTBOperatorCpu_3 {
// src: PC_PDB_2019 0x141e819b0
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* unpacked) : m_currentUnpacked(unpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			blendData.m_component = *m_currentUnpacked;
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = v;
		}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			vertexData.m_blendValue.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			blendData.m_component.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			v.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess);
};

template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock(
	const LOCAL_BLOCK* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const POS_COMP& positionAccess,
	const NORM_COMP& normalAccess,
	const TANG_COMP& tangentAccess,
	const BITANG_COMP& biTangentAccess)
{
	hkMath::prefetch128(current1BlendBlock);
	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
	BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
	BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
	for (int i = 0; i < 16; ++i)
	{
		const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
		const hkMatrix4f& m = compositeMatrices[*boneIndices];
		typename NORM_COMP::BlendData normalBlend;
		normalBlock.unpack(normalBlend);
		typename TANG_COMP::BlendData tangentBlend;
		tangentBlock.unpack(tangentBlend);
		typename BITANG_COMP::BlendData biTangentBlend;
		biTangentBlock.unpack(biTangentBlend);
		hkVector4f posTransformed;
		m.multiplyVector(*localPosition, posTransformed);
		normalBlend.transform(m);
		tangentBlend.transform(m);
		biTangentBlend.transform(m);
		++localPosition;
		normalBlock.next();
		tangentBlock.next();
		biTangentBlock.next();
		++boneIndices;
		positionAccess.store(vertexIndex, posTransformed);
		normalAccess.store(vertexIndex, normalBlend);
		tangentAccess.store(vertexIndex, tangentBlend);
		biTangentAccess.store(vertexIndex, biTangentBlend);
	}
}

template void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<
	hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclBoneSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_hclBoneSpaceSkinPNTBOperatorCpu_3
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e81b90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_hclBoneSpaceSkinPNTBOperatorCpu_4 {
// src: PC_PDB_2019 0x141e81b90
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* unpacked) : m_currentUnpacked(unpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			blendData.m_component = *m_currentUnpacked;
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = v;
		}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			vertexData.m_blendValue.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			blendData.m_component.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			v.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess);
};

template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock(
	const LOCAL_BLOCK* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const POS_COMP& positionAccess,
	const NORM_COMP& normalAccess,
	const TANG_COMP& tangentAccess,
	const BITANG_COMP& biTangentAccess)
{
	hkMath::prefetch128(current1BlendBlock);
	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
	BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
	BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
	for (int i = 0; i < 16; ++i)
	{
		const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
		const hkMatrix4f& m = compositeMatrices[*boneIndices];
		typename NORM_COMP::BlendData normalBlend;
		normalBlock.unpack(normalBlend);
		typename TANG_COMP::BlendData tangentBlend;
		tangentBlock.unpack(tangentBlend);
		typename BITANG_COMP::BlendData biTangentBlend;
		biTangentBlock.unpack(biTangentBlend);
		hkVector4f posTransformed;
		m.multiplyVector(*localPosition, posTransformed);
		normalBlend.transform(m);
		tangentBlend.transform(m);
		biTangentBlend.transform(m);
		++localPosition;
		normalBlock.next();
		tangentBlock.next();
		biTangentBlock.next();
		++boneIndices;
		positionAccess.store(vertexIndex, posTransformed);
		normalAccess.store(vertexIndex, normalBlend);
		tangentAccess.store(vertexIndex, tangentBlend);
		biTangentAccess.store(vertexIndex, biTangentBlend);
	}
}

template void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<
	hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclBoneSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&);
}   // namespace ns_hclBoneSpaceDeformer_boneSpaceDeformOneBlendBlock_hclBoneSpaceSkinPNTBOperatorCpu_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e81d80
namespace ns_hclBoneSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_FloatComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4 {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;

    __forceinline void transformDirection(const hkVector4& directionIn, hkVector4& directionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(directionIn);
        hkVector4 yb; yb.setBroadcast<1>(directionIn);
        hkVector4 zb; zb.setBroadcast<2>(directionIn);
        hkVector4 t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4& positionIn, hkVector4& positionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(positionIn);
        hkVector4 yb; yb.setBroadcast<1>(positionIn);
        hkVector4 zb; zb.setBroadcast<2>(positionIn);
        hkVector4 t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4& a, const hkMatrix4& b)
    {
        hkVector4 col0; a.transformDirection(b.m_col0, col0);
        hkVector4 col1; a.transformDirection(b.m_col1, col1);
        hkVector4 col2; a.transformDirection(b.m_col2, col2);
        hkVector4 col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct MatrixSource {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4> m_matrices;   // +0x10
};

struct MatrixTransform {
    uint8_t unk00[0xc0];
    hkMatrix4 m_transform;           // +0xc0
};

struct MatrixPreparer {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;   // hkLifoAllocator TLS slot
extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char str_Et[];
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_FloatComponent(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void hclBoneSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_FloatComponent(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = source->m_matrices.m_size;
    }

    hkMatrix4* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4*>(cur);
        } else {
            matrices = static_cast<hkMatrix4*>(hkLifoAllocator_allocateFromNewSlab(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4* src = source->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, str_Et);

    hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_FloatComponent(self->m_consumer, context, matrices, transform);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        hkLifoAllocator_slowBlockFree(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4)));
    }
}
}   // namespace ns_hclBoneSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_FloatComponent

// @f4 0x141e821a0
namespace ns_hclBoneSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOperatorC {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4 {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;

    __forceinline void transformDirection(const hkVector4& directionIn, hkVector4& directionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(directionIn);
        hkVector4 yb; yb.setBroadcast<1>(directionIn);
        hkVector4 zb; zb.setBroadcast<2>(directionIn);
        hkVector4 t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4& positionIn, hkVector4& positionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(positionIn);
        hkVector4 yb; yb.setBroadcast<1>(positionIn);
        hkVector4 zb; zb.setBroadcast<2>(positionIn);
        hkVector4 t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4& a, const hkMatrix4& b)
    {
        hkVector4 col0; a.transformDirection(b.m_col0, col0);
        hkVector4 col1; a.transformDirection(b.m_col1, col1);
        hkVector4 col2; a.transformDirection(b.m_col2, col2);
        hkVector4 col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct MatrixSource {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4> m_matrices;   // +0x10
};

struct MatrixTransform {
    uint8_t unk00[0xc0];
    hkMatrix4 m_transform;           // +0xc0
};

struct MatrixPreparer {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;   // hkLifoAllocator TLS slot
extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char str_Et[];
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void hclBoneSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOperatorC(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = source->m_matrices.m_size;
    }

    hkMatrix4* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4*>(cur);
        } else {
            matrices = static_cast<hkMatrix4*>(hkLifoAllocator_allocateFromNewSlab(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4* src = source->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, str_Et);

    hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera(self->m_consumer, context, matrices, transform);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        hkLifoAllocator_slowBlockFree(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4)));
    }
}
}   // namespace ns_hclBoneSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOperatorC

// @f4 0x141e825c0
namespace ns_hclBoneSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOperatorC_2 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4 {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;

    __forceinline void transformDirection(const hkVector4& directionIn, hkVector4& directionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(directionIn);
        hkVector4 yb; yb.setBroadcast<1>(directionIn);
        hkVector4 zb; zb.setBroadcast<2>(directionIn);
        hkVector4 t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4& positionIn, hkVector4& positionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(positionIn);
        hkVector4 yb; yb.setBroadcast<1>(positionIn);
        hkVector4 zb; zb.setBroadcast<2>(positionIn);
        hkVector4 t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4& a, const hkMatrix4& b)
    {
        hkVector4 col0; a.transformDirection(b.m_col0, col0);
        hkVector4 col1; a.transformDirection(b.m_col1, col1);
        hkVector4 col2; a.transformDirection(b.m_col2, col2);
        hkVector4 col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct MatrixSource {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4> m_matrices;   // +0x10
};

struct MatrixTransform {
    uint8_t unk00[0xc0];
    hkMatrix4 m_transform;           // +0xc0
};

struct MatrixPreparer {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;   // hkLifoAllocator TLS slot
extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char str_Et[];
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_2(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void hclBoneSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOperatorC_2(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = source->m_matrices.m_size;
    }

    hkMatrix4* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4*>(cur);
        } else {
            matrices = static_cast<hkMatrix4*>(hkLifoAllocator_allocateFromNewSlab(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4* src = source->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, str_Et);

    hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_2(self->m_consumer, context, matrices, transform);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        hkLifoAllocator_slowBlockFree(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4)));
    }
}
}   // namespace ns_hclBoneSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOperatorC_2

// @f4 0x141e829e0
namespace ns_hclBoneSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOperatorC_3 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4 {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;

    __forceinline void transformDirection(const hkVector4& directionIn, hkVector4& directionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(directionIn);
        hkVector4 yb; yb.setBroadcast<1>(directionIn);
        hkVector4 zb; zb.setBroadcast<2>(directionIn);
        hkVector4 t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4& positionIn, hkVector4& positionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(positionIn);
        hkVector4 yb; yb.setBroadcast<1>(positionIn);
        hkVector4 zb; zb.setBroadcast<2>(positionIn);
        hkVector4 t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4& a, const hkMatrix4& b)
    {
        hkVector4 col0; a.transformDirection(b.m_col0, col0);
        hkVector4 col1; a.transformDirection(b.m_col1, col1);
        hkVector4 col2; a.transformDirection(b.m_col2, col2);
        hkVector4 col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct MatrixSource {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4> m_matrices;   // +0x10
};

struct MatrixTransform {
    uint8_t unk00[0xc0];
    hkMatrix4 m_transform;           // +0xc0
};

struct MatrixPreparer {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;   // hkLifoAllocator TLS slot
extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char str_Et[];
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_3(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void hclBoneSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOperatorC_3(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = source->m_matrices.m_size;
    }

    hkMatrix4* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4*>(cur);
        } else {
            matrices = static_cast<hkMatrix4*>(hkLifoAllocator_allocateFromNewSlab(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4* src = source->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, str_Et);

    hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_3(self->m_consumer, context, matrices, transform);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        hkLifoAllocator_slowBlockFree(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4)));
    }
}
}   // namespace ns_hclBoneSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOperatorC_3

// @f4 0x141e82e00
namespace ns_hclBoneSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOperatorC_4 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4 {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;

    __forceinline void transformDirection(const hkVector4& directionIn, hkVector4& directionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(directionIn);
        hkVector4 yb; yb.setBroadcast<1>(directionIn);
        hkVector4 zb; zb.setBroadcast<2>(directionIn);
        hkVector4 t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4& positionIn, hkVector4& positionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(positionIn);
        hkVector4 yb; yb.setBroadcast<1>(positionIn);
        hkVector4 zb; zb.setBroadcast<2>(positionIn);
        hkVector4 t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4& a, const hkMatrix4& b)
    {
        hkVector4 col0; a.transformDirection(b.m_col0, col0);
        hkVector4 col1; a.transformDirection(b.m_col1, col1);
        hkVector4 col2; a.transformDirection(b.m_col2, col2);
        hkVector4 col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct MatrixSource {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4> m_matrices;   // +0x10
};

struct MatrixTransform {
    uint8_t unk00[0xc0];
    hkMatrix4 m_transform;           // +0xc0
};

struct MatrixPreparer {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;   // hkLifoAllocator TLS slot
extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char str_Et[];
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_4(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void hclBoneSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOperatorC_4(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = source->m_matrices.m_size;
    }

    hkMatrix4* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4*>(cur);
        } else {
            matrices = static_cast<hkMatrix4*>(hkLifoAllocator_allocateFromNewSlab(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4* src = source->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, str_Et);

    hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_4(self->m_consumer, context, matrices, transform);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        hkLifoAllocator_slowBlockFree(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4)));
    }
}
}   // namespace ns_hclBoneSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOperatorC_4

// @f4 0x141e83220
namespace ns_hclBoneSpaceSkinOperator_executeCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4 {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;

    __forceinline void transformDirection(const hkVector4& directionIn, hkVector4& directionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(directionIn);
        hkVector4 yb; yb.setBroadcast<1>(directionIn);
        hkVector4 zb; zb.setBroadcast<2>(directionIn);
        hkVector4 t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4& positionIn, hkVector4& positionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(positionIn);
        hkVector4 yb; yb.setBroadcast<1>(positionIn);
        hkVector4 zb; zb.setBroadcast<2>(positionIn);
        hkVector4 t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4& a, const hkMatrix4& b)
    {
        hkVector4 col0; a.transformDirection(b.m_col0, col0);
        hkVector4 col1; a.transformDirection(b.m_col1, col1);
        hkVector4 col2; a.transformDirection(b.m_col2, col2);
        hkVector4 col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct MatrixSource {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4> m_matrices;   // +0x10
};

struct MatrixTransform {
    uint8_t unk00[0xc0];
    hkMatrix4 m_transform;           // +0xc0
};

struct MatrixPreparer {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;   // hkLifoAllocator TLS slot
extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char str_Et[];
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void hclBoneSpaceSkinOperator_executeCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = source->m_matrices.m_size;
    }

    hkMatrix4* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4*>(cur);
        } else {
            matrices = static_cast<hkMatrix4*>(hkLifoAllocator_allocateFromNewSlab(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4* src = source->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, str_Et);

    hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent(self->m_consumer, context, matrices, transform);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        hkLifoAllocator_slowBlockFree(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4)));
    }
}
}   // namespace ns_hclBoneSpaceSkinOperator_executeCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent

// @f4 0x141e83640
namespace ns_hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNTBOperatorCpu {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4 {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;

    __forceinline void transformDirection(const hkVector4& directionIn, hkVector4& directionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(directionIn);
        hkVector4 yb; yb.setBroadcast<1>(directionIn);
        hkVector4 zb; zb.setBroadcast<2>(directionIn);
        hkVector4 t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4& positionIn, hkVector4& positionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(positionIn);
        hkVector4 yb; yb.setBroadcast<1>(positionIn);
        hkVector4 zb; zb.setBroadcast<2>(positionIn);
        hkVector4 t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4& a, const hkMatrix4& b)
    {
        hkVector4 col0; a.transformDirection(b.m_col0, col0);
        hkVector4 col1; a.transformDirection(b.m_col1, col1);
        hkVector4 col2; a.transformDirection(b.m_col2, col2);
        hkVector4 col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct MatrixSource {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4> m_matrices;   // +0x10
};

struct MatrixTransform {
    uint8_t unk00[0xc0];
    hkMatrix4 m_transform;           // +0xc0
};

struct MatrixPreparer {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;   // hkLifoAllocator TLS slot
extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char str_Et[];
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNTBOperatorCpu(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = source->m_matrices.m_size;
    }

    hkMatrix4* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4*>(cur);
        } else {
            matrices = static_cast<hkMatrix4*>(hkLifoAllocator_allocateFromNewSlab(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4* src = source->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, str_Et);

    hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu(self->m_consumer, context, matrices, transform);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        hkLifoAllocator_slowBlockFree(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4)));
    }
}
}   // namespace ns_hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNTBOperatorCpu

// @f4 0x141e83a60
namespace ns_hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNTBOperatorCpu_2 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4 {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;

    __forceinline void transformDirection(const hkVector4& directionIn, hkVector4& directionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(directionIn);
        hkVector4 yb; yb.setBroadcast<1>(directionIn);
        hkVector4 zb; zb.setBroadcast<2>(directionIn);
        hkVector4 t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4& positionIn, hkVector4& positionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(positionIn);
        hkVector4 yb; yb.setBroadcast<1>(positionIn);
        hkVector4 zb; zb.setBroadcast<2>(positionIn);
        hkVector4 t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4& a, const hkMatrix4& b)
    {
        hkVector4 col0; a.transformDirection(b.m_col0, col0);
        hkVector4 col1; a.transformDirection(b.m_col1, col1);
        hkVector4 col2; a.transformDirection(b.m_col2, col2);
        hkVector4 col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct MatrixSource {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4> m_matrices;   // +0x10
};

struct MatrixTransform {
    uint8_t unk00[0xc0];
    hkMatrix4 m_transform;           // +0xc0
};

struct MatrixPreparer {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;   // hkLifoAllocator TLS slot
extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char str_Et[];
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_2(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNTBOperatorCpu_2(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = source->m_matrices.m_size;
    }

    hkMatrix4* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4*>(cur);
        } else {
            matrices = static_cast<hkMatrix4*>(hkLifoAllocator_allocateFromNewSlab(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4* src = source->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, str_Et);

    hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_2(self->m_consumer, context, matrices, transform);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        hkLifoAllocator_slowBlockFree(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4)));
    }
}
}   // namespace ns_hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNTBOperatorCpu_2

// @f4 0x141e83e80
namespace ns_hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNTBOperatorCpu_3 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4 {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;

    __forceinline void transformDirection(const hkVector4& directionIn, hkVector4& directionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(directionIn);
        hkVector4 yb; yb.setBroadcast<1>(directionIn);
        hkVector4 zb; zb.setBroadcast<2>(directionIn);
        hkVector4 t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4& positionIn, hkVector4& positionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(positionIn);
        hkVector4 yb; yb.setBroadcast<1>(positionIn);
        hkVector4 zb; zb.setBroadcast<2>(positionIn);
        hkVector4 t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4& a, const hkMatrix4& b)
    {
        hkVector4 col0; a.transformDirection(b.m_col0, col0);
        hkVector4 col1; a.transformDirection(b.m_col1, col1);
        hkVector4 col2; a.transformDirection(b.m_col2, col2);
        hkVector4 col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct MatrixSource {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4> m_matrices;   // +0x10
};

struct MatrixTransform {
    uint8_t unk00[0xc0];
    hkMatrix4 m_transform;           // +0xc0
};

struct MatrixPreparer {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;   // hkLifoAllocator TLS slot
extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char str_Et[];
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_3(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNTBOperatorCpu_3(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = source->m_matrices.m_size;
    }

    hkMatrix4* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4*>(cur);
        } else {
            matrices = static_cast<hkMatrix4*>(hkLifoAllocator_allocateFromNewSlab(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4* src = source->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, str_Et);

    hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_3(self->m_consumer, context, matrices, transform);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        hkLifoAllocator_slowBlockFree(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4)));
    }
}
}   // namespace ns_hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNTBOperatorCpu_3

// @f4 0x141e842a0
namespace ns_hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNTBOperatorCpu_4 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4 {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;

    __forceinline void transformDirection(const hkVector4& directionIn, hkVector4& directionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(directionIn);
        hkVector4 yb; yb.setBroadcast<1>(directionIn);
        hkVector4 zb; zb.setBroadcast<2>(directionIn);
        hkVector4 t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4& positionIn, hkVector4& positionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(positionIn);
        hkVector4 yb; yb.setBroadcast<1>(positionIn);
        hkVector4 zb; zb.setBroadcast<2>(positionIn);
        hkVector4 t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4& a, const hkMatrix4& b)
    {
        hkVector4 col0; a.transformDirection(b.m_col0, col0);
        hkVector4 col1; a.transformDirection(b.m_col1, col1);
        hkVector4 col2; a.transformDirection(b.m_col2, col2);
        hkVector4 col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct MatrixSource {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4> m_matrices;   // +0x10
};

struct MatrixTransform {
    uint8_t unk00[0xc0];
    hkMatrix4 m_transform;           // +0xc0
};

struct MatrixPreparer {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;   // hkLifoAllocator TLS slot
extern "C" uint32_t hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern "C" const char str_Et[];
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_4(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNTBOperatorCpu_4(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = source->m_matrices.m_size;
    }

    hkMatrix4* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4*>(cur);
        } else {
            matrices = static_cast<hkMatrix4*>(hkLifoAllocator_allocateFromNewSlab(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4* src = source->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, str_Et);

    hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_4(self->m_consumer, context, matrices, transform);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        hkLifoAllocator_slowBlockFree(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4)));
    }
}
}   // namespace ns_hclBoneSpaceSkinOperator_executeCpu_hclBoneSpaceSkinPNTBOperatorCpu_4
