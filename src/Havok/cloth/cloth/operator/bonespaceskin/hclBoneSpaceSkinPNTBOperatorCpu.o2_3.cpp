// Functions of Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinPNTBOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e74890
namespace ns_hclBoneSpaceSkinPNTBOperator_ctor_void {
extern "C" {
    extern void* hclBoneSpaceSkinPNTBOperator_vftable[];
    void __fastcall hclBoneSpaceSkinOperator_ctor(void* p, uint32_t id);
    void __fastcall hkStringPtr_operator_assign_char(void* dst, const char* s);
}

struct _141e74890_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141e74890_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141e74890_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x80];
    _141e74890_Base(uint32_t id) { hclBoneSpaceSkinOperator_ctor(this, id); }
};

struct _141e74890_Mid : public _141e74890_Base {
    _141e74890_Mid(uint32_t id) : _141e74890_Base(id) {
        vtbl = hclBoneSpaceSkinPNTBOperator_vftable;
    }
};

struct _141e74890_Op : public _141e74890_Mid {
    _141e74890_Arr a1;
    _141e74890_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141e74890_Op();
};

_141e74890_Op::_141e74890_Op() : _141e74890_Mid(0x15) {
    hkStringPtr_operator_assign_char(nameSlot, "Bone-Space Skin Operator (PNTB)");
}
}   // namespace ns_hclBoneSpaceSkinPNTBOperator_ctor_void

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
extern const char string_2312[];
extern const char string_92[];

inline void endSkinTimer(hkMonitorStream& monitor)
{
    monitor.addTimerCommand(string_92);
}

// src: PC_PDB_2019 0x141e74a60
void hclBoneSpaceSkinPNTBOperator::executeCpu(const hclTransformSet& transformSet, const hclBuffer& buffer) const
{
    using namespace hclNSBoneSpaceDeformer;
    typedef hclBoneSpaceDeformer::LocalBlockPNTB PackedBlock;
    typedef hclBoneSpaceDeformer::LocalBlockUnpackedPNTB UnpackedBlock;

    hkMonitorStream* monitor = hkMonitorStream_m_instance.getData();
    monitor->addTimerCommand(string_2312);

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
