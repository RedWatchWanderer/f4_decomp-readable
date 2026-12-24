// Functions of Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinPNTOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e69c70
namespace ns_hclBoneSpaceSkinPNTOperator_ctor_void {
extern "C" {
    extern void* hclBoneSpaceSkinPNTOperator_vftable[];
    void __fastcall hclBoneSpaceSkinOperator_ctor(void* p, uint32_t id);
    void __fastcall hkStringPtr_operator_assign_char(void* dst, const char* s);
}

struct _141e69c70_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141e69c70_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141e69c70_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x80];
    _141e69c70_Base(uint32_t id) { hclBoneSpaceSkinOperator_ctor(this, id); }
};

struct _141e69c70_Mid : public _141e69c70_Base {
    _141e69c70_Mid(uint32_t id) : _141e69c70_Base(id) {
        vtbl = hclBoneSpaceSkinPNTOperator_vftable;
    }
};

struct _141e69c70_Op : public _141e69c70_Mid {
    _141e69c70_Arr a1;
    _141e69c70_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141e69c70_Op();
};

_141e69c70_Op::_141e69c70_Op() : _141e69c70_Mid(0x14) {
    hkStringPtr_operator_assign_char(nameSlot, "Bone-Space Skin Operator (PNT)");
}
}   // namespace ns_hclBoneSpaceSkinPNTOperator_ctor_void

// @f4 0x141e69da0
namespace ns_hclBoneSpaceSkinPNTOperator_spuElfsSupported {
class hclBoneSpaceSkinPNTOperator;

unsigned int hclBoneSpaceSkinPNTOperator_spuElfsSupported(const hclBoneSpaceSkinPNTOperator*)
{
    return 0x1u;
}
}   // namespace ns_hclBoneSpaceSkinPNTOperator_spuElfsSupported

// @f4 0x141e69db0
namespace ns_hclBoneSpaceSkinPNTOperator_spuSupported {
unsigned char* hclBoneSpaceSkinPNTOperator_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace ns_hclBoneSpaceSkinPNTOperator_spuSupported

// @f4 0x141e69dc0
namespace ns_hclBoneSpaceSkinPNTOperator_getBufferUsage {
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

void hclBoneSpaceSkinPNTOperator_getBufferUsage(Object* apThis, unsigned __int64 auiArg1)
{
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k38, auiArg1, apThis->u30, 0);
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k38, auiArg1, apThis->u30, 1);
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k38, auiArg1, apThis->u30, 2);
}
}   // namespace ns_hclBoneSpaceSkinPNTOperator_getBufferUsage

// @f4 0x141e69e30
namespace ns_hclBoneSpaceSkinPNTOperator_executeCpu {
extern unsigned long hkMonitorStream_m_instance; // Monitor stream TLS slot.
extern const char string_92[]; // Monitor stream timer-end command.

class hkMonitorStream
{
public:
    static hkMonitorStream* getInstancePtr()
    {
        return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    void addTimer(const char* command)
    {
        if (m_end < m_capacity) {
            TimerCommand* timer = reinterpret_cast<TimerCommand*>(m_end);
            timer->m_command = command;
            timer->m_time = static_cast<unsigned int>(__rdtsc());
            m_end = reinterpret_cast<char*>(timer + 1);
        }
    }

private:
    struct TimerCommand
    {
        const char* m_command;
        unsigned int m_time;
        unsigned int m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacityEnd;
    char* m_capacity;
};

class hclTransformSet;
class hclBuffer
{
public:
    struct Component
    {
        signed char m_flags;
        unsigned char unknownComponentData[0x17];
    };

    unsigned char unknownBufferData[0x20];
    Component m_position;
    unsigned char unknownPositionData[0x10];
    Component m_normal;
    Component m_tangent;
};

class hclBoneSpaceDeformer
{
public:
    struct LocalBlockPNT;
    struct LocalBlockUnpackedPNT;
};

namespace hclNSBoneSpaceDeformer
{
struct PackedBlockData;
struct UnpackedBlockData;
struct FloatComponent;
struct SIMDComponent;
struct IgnoreComponent;
}

class hclBoneSpaceSkinOperator : public hkReferencedObject
{
protected:
    template <class Block, class Data, class Position, class Normal, class Tangent, class Bitangent>
    void _executeCpu(const Block* localBlocks, const hclTransformSet& transforms, const hclBuffer& buffer) const;

private:
    unsigned char unknownSkinOperatorData[0x80];
};

class hclBoneSpaceSkinPNTOperator : public hclBoneSpaceSkinOperator
{
public:
    void executeCpu(const hclTransformSet& transforms, const hclBuffer& buffer) const;

private:
    hkArray<hclBoneSpaceDeformer::LocalBlockPNT, hkContainerHeapAllocator> m_localPNTs;
    hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNT, hkContainerHeapAllocator> m_localUnpackedPNTs;
};

// src: PC_PDB_2019 0x141e69e30
void hclBoneSpaceSkinPNTOperator::executeCpu(const hclTransformSet& transforms, const hclBuffer& buffer) const
{
    using namespace hclNSBoneSpaceDeformer;
    typedef hclBoneSpaceDeformer::LocalBlockPNT LocalBlockPNT;
    typedef hclBoneSpaceDeformer::LocalBlockUnpackedPNT LocalBlockUnpackedPNT;

    hkMonitorStream* monitor = hkMonitorStream::getInstancePtr();
    monitor->addTimer("TtBone-Space Skin (PNT)");

    const int simdTangent = buffer.m_tangent.m_flags & 1;
    const int format =
        ((buffer.m_normal.m_flags & 1) ? 0x10 : 0) + ((buffer.m_position.m_flags & 1) ? 0x100 : 0) + simdTangent;

    if (m_localPNTs.getSize() > 0) {
        const LocalBlockPNT* blocks = m_localPNTs.begin();
        switch (format) {
        case 0x100:
            _executeCpu<LocalBlockPNT, PackedBlockData, SIMDComponent, FloatComponent, FloatComponent, IgnoreComponent>(
                blocks, transforms, buffer);
            break;
        case 0x110:
            _executeCpu<LocalBlockPNT, PackedBlockData, SIMDComponent, SIMDComponent, FloatComponent, IgnoreComponent>(
                blocks, transforms, buffer);
            break;
        case 0x111:
            _executeCpu<LocalBlockPNT, PackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent, IgnoreComponent>(
                blocks, transforms, buffer);
            break;
        default:
            _executeCpu<LocalBlockPNT, PackedBlockData, FloatComponent, FloatComponent, FloatComponent, IgnoreComponent>(
                blocks, transforms, buffer);
            break;
        }
    } else {
        const LocalBlockUnpackedPNT* blocks = m_localUnpackedPNTs.begin();
        switch (format) {
        case 0x100:
            _executeCpu<LocalBlockUnpackedPNT, UnpackedBlockData, SIMDComponent, FloatComponent, FloatComponent,
                IgnoreComponent>(blocks, transforms, buffer);
            break;
        case 0x110:
            _executeCpu<LocalBlockUnpackedPNT, UnpackedBlockData, SIMDComponent, SIMDComponent, FloatComponent,
                IgnoreComponent>(blocks, transforms, buffer);
            break;
        case 0x111:
            _executeCpu<LocalBlockUnpackedPNT, UnpackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent,
                IgnoreComponent>(blocks, transforms, buffer);
            break;
        default:
            _executeCpu<LocalBlockUnpackedPNT, UnpackedBlockData, FloatComponent, FloatComponent, FloatComponent,
                IgnoreComponent>(blocks, transforms, buffer);
            break;
        }
    }

    monitor->addTimer(string_92);
}
}   // namespace ns_hclBoneSpaceSkinPNTOperator_executeCpu
