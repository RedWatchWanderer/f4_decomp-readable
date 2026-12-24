// Functions of Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x141eb42e0
namespace ns_hclBoneSpaceMeshMeshDeformPOperator_ctor_void {
extern "C" {
    extern void* hclBoneSpaceMeshMeshDeformPOperator_vftable[];
    void __fastcall hclBoneSpaceMeshMeshDeformOperator_ctor(void* p, uint32_t id);
    void __fastcall hkStringPtr_operator_assign_char(void* dst, const char* s);
}

struct _141eb42e0_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141eb42e0_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141eb42e0_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x88];
    _141eb42e0_Base(uint32_t id) { hclBoneSpaceMeshMeshDeformOperator_ctor(this, id); }
};

struct _141eb42e0_Mid : public _141eb42e0_Base {
    _141eb42e0_Mid(uint32_t id) : _141eb42e0_Base(id) {
        vtbl = hclBoneSpaceMeshMeshDeformPOperator_vftable;
    }
};

struct _141eb42e0_Op : public _141eb42e0_Mid {
    _141eb42e0_Arr a1;
    _141eb42e0_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141eb42e0_Op();
};

_141eb42e0_Op::_141eb42e0_Op() : _141eb42e0_Mid(0x1a) {
    hkStringPtr_operator_assign_char(nameSlot, "Bone-Space Mesh Mesh Deform Operator (P)");
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPOperator_ctor_void

// @f4 0x141eb4350
namespace ns_hclBoneSpaceMeshMeshDeformPOperator_dtor {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

// A heap block of 256-byte items; the top bit of capacity marks storage that must not be freed.
struct HeapArray {
    void* items;            // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0c
};

struct Operator_141eb4350 {
    const void* vtable;     // 0x00
    uint8_t unk08[0x90];
    HeapArray second;   // 0x98 (size at 0xa0, capacity at 0xa4)
    HeapArray first;    // 0xa8
};

extern const char hclBoneSpaceMeshMeshDeformPOperator_vftable;
extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hclBoneSpaceMeshMeshDeformOperator_dtor(Operator_141eb4350* self);

static inline MemoryAllocator* Allocator()
{
    return reinterpret_cast<MemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

static inline void Release(HeapArray* array)
{
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->unk20(array->items, (capacity & 0x3fffffff) * 256);
    array->items = 0;
    array->capacity = 0x80000000;
}

void hclBoneSpaceMeshMeshDeformPOperator_dtor(Operator_141eb4350* self)
{
    self->vtable = &hclBoneSpaceMeshMeshDeformPOperator_vftable;
    Release(&self->first);
    Release(&self->second);
    hclBoneSpaceMeshMeshDeformOperator_dtor(self);
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPOperator_dtor

// @f4 0x141eb4410
namespace ns_hclBoneSpaceMeshMeshDeformPOperator_spuElfsSupported {
class hclBoneSpaceMeshMeshDeformPOperator;

unsigned int hclBoneSpaceMeshMeshDeformPOperator_spuElfsSupported(const hclBoneSpaceMeshMeshDeformPOperator*)
{
    return 1u;
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPOperator_spuElfsSupported

// @f4 0x141eb4420
namespace ns_hclBoneSpaceMeshMeshDeformPOperator_spuSupported {
void hclBoneSpaceMeshMeshDeformOperator_spuSupported(void*, void*);

void* hclBoneSpaceMeshMeshDeformPOperator_spuSupported(void* apArg1, void* apArg2)
{
    hclBoneSpaceMeshMeshDeformOperator_spuSupported(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPOperator_spuSupported

// @f4 0x141eb4440
namespace ns_hclBoneSpaceMeshMeshDeformPOperator_getBufferUsage {
struct hclBufferUsageRecorder;
// The deformer embedded in the operator.
struct hclBoneSpaceDeformer
{
    uint8_t data[0x40];
};

void hclBufferUsageTracker_flagTrianglesRead(hclBufferUsageRecorder* recorder, uint32_t bufferIndex);
void hclBufferUsageTracker_flagAllVerticesRead(hclBufferUsageRecorder* recorder, uint32_t bufferIndex, uint32_t flags);
void hclBoneSpaceDeformer_flagVerticesWritten(hclBoneSpaceDeformer* deformer, hclBufferUsageRecorder* recorder, uint32_t bufferIndex,
                   uint32_t flags);

// Cloth operator that deforms one mesh by another in bone space (hclBoneSpaceMeshMeshDeformPOperator).
struct hclBoneSpaceMeshMeshDeformPOperator
{
    uint8_t header[0x20];
    uint32_t inputBufferIndex;   // 0x20
    uint32_t outputBufferIndex;  // 0x24
    uint8_t pad28[0x18];
    hclBoneSpaceDeformer boneSpaceDeformer;  // 0x40

    void getBufferUsage(hclBufferUsageRecorder* recorder);
};

// Records which buffers the operator reads and writes.
void hclBoneSpaceMeshMeshDeformPOperator::getBufferUsage(hclBufferUsageRecorder* recorder)
{
    hclBufferUsageTracker_flagTrianglesRead(recorder, inputBufferIndex);
    hclBufferUsageTracker_flagAllVerticesRead(recorder, inputBufferIndex, 0);
    hclBoneSpaceDeformer_flagVerticesWritten(&boneSpaceDeformer, recorder, outputBufferIndex, 0);
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPOperator_getBufferUsage

// @f4 0x141eb4490
namespace ns_hclBoneSpaceMeshMeshDeformPOperator_executeCpu {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// The TLS slot of the per-thread hkMonitorStream.
extern unsigned long hkMonitorStream_m_instance;

struct hkMonitorStreamTimerCommand {
    const char* m_commandAndMonitor;
    unsigned int m_time0;
    unsigned int m_time1;

    void setTime() { m_time0 = static_cast<unsigned int>(__rdtsc()); }
};

class hkMonitorStream {
public:
    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

    void timerCommand(const char* command) {
        if (m_end < m_capacityMinus16) {
            hkMonitorStreamTimerCommand* h = reinterpret_cast<hkMonitorStreamTimerCommand*>(m_end);
            h->m_commandAndMonitor = command;
            h->setTime();
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

template <class T, class Allocator>
class hkArray {
public:
    int getSize() const { return m_size; }
    const T* begin() const { return m_data; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};

class hclVectorBuffer {
public:
    enum {
        FLAG_ALIGNED = 0x1
    };

    void* m_bufferStart;
    int m_bufferStride;
    int m_unknown0C;
    unsigned char m_flags;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;
};

class hclBuffer : public hkReferencedObject {
public:
    hclVectorBuffer m_positions;
};

struct hclBoneSpaceDeformer {
    struct LocalBlockP {};
    struct LocalBlockUnpackedP {};
};

namespace hclNSBoneSpaceDeformer {
struct PackedBlockData {};
struct UnpackedBlockData {};
struct FloatComponent {};
struct SIMDComponent {};
struct IgnoreComponent {};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceMeshMeshDeformOperator {
public:
    virtual ~hclBoneSpaceMeshMeshDeformOperator();

protected:
    template <class LOCAL_BLOCK, class BLOCK_DATA, class P_COMPONENT, class N_COMPONENT, class T_COMPONENT, class B_COMPONENT>
    void _executeCpu(const LOCAL_BLOCK* localBlocks, const hclBuffer& inputMesh, const hclBuffer& bufferOut) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
};

class hclBoneSpaceMeshMeshDeformPOperator : public hclBoneSpaceMeshMeshDeformOperator {
public:
    void executeCpu(const hclBuffer& inputMesh, const hclBuffer& bufferOut) const;

    hkArray<hclBoneSpaceDeformer::LocalBlockP, hkContainerHeapAllocator> m_localPs;
    hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator> m_localUnpackedPs;
};

// src: PC_PDB_2019 0x141eb4490
void hclBoneSpaceMeshMeshDeformPOperator::executeCpu(const hclBuffer& inputMesh, const hclBuffer& bufferOut) const {
    using namespace hclNSBoneSpaceDeformer;

    hkMonitorStream& mStream = hkMonitorStream::getInstance();
    mStream.timerCommand("TtBone-Space Mesh Mesh Deform (P)");

    if (m_localPs.getSize() > 0) {
        if (bufferOut.m_positions.m_flags & hclVectorBuffer::FLAG_ALIGNED) {
            _executeCpu<hclBoneSpaceDeformer::LocalBlockP, PackedBlockData, SIMDComponent, IgnoreComponent, IgnoreComponent,
                        IgnoreComponent>(m_localPs.begin(), inputMesh, bufferOut);
        } else {
            _executeCpu<hclBoneSpaceDeformer::LocalBlockP, PackedBlockData, FloatComponent, IgnoreComponent, IgnoreComponent,
                        IgnoreComponent>(m_localPs.begin(), inputMesh, bufferOut);
        }
    } else {
        if (bufferOut.m_positions.m_flags & hclVectorBuffer::FLAG_ALIGNED) {
            _executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedP, UnpackedBlockData, SIMDComponent, IgnoreComponent,
                        IgnoreComponent, IgnoreComponent>(m_localUnpackedPs.begin(), inputMesh, bufferOut);
        } else {
            _executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedP, UnpackedBlockData, FloatComponent, IgnoreComponent,
                        IgnoreComponent, IgnoreComponent>(m_localUnpackedPs.begin(), inputMesh, bufferOut);
        }
    }

    mStream.timerCommand("Et");
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPOperator_executeCpu
